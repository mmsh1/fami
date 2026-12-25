#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include "cartridge.h"
#include "ines.h"
#include "mapper0.h"
#include "mapper1.h"
#include "mapper2.h"
#include "mapper3.h"
#include "mapper4.h"
#include "mapper7.h"

enum {
	PRG_ROM_BANK_SIZE = 0x4000,
	CHR_ROM_BANK_SIZE = 0x2000,
	CHR_RAM_BANK_SIZE = 0x2000,
	TRAINER_SIZE = 512
};

enum {
	MAPPER_NROM = 0,
	MAPPER_SXROM = 1,
	MAPPER_UXROM = 2,
	MAPPER_CNROM = 3,
	MAPPER_TXROM = 4,
	MAPPER_AXROM = 7,
	MAPPER_PXROM = 9
};


static int apply_header(cartridge *, struct ines_header *);
static int init_mapper(cartridge *);
static uint8_t* load_block(uint64_t);
static uint8_t* load_block_from_file(FILE *, uint64_t);
static int load_payload(FILE *, cartridge *, const struct ines_header *);
static void print_rom_info(cartridge *);

static inline int has_trainer(uint8_t flags6) { return flags6 & TRAINER_MASK; }
static inline int skip_trainer(FILE *rom)     { return fseek(rom, TRAINER_SIZE, SEEK_CUR); }

static inline mirroring_type
get_mirroring_type(uint8_t flags6)
{
	if (flags6 & ALT_LAYOUT_MASK) {
		return FOUR_SCREEN;
	}
	if (flags6 & MIRRORING_MASK) {
		return VERTICAL_MIRRORING;
	}
	return HORIZONTAL_MIRRORING;
}

static int
apply_header(cartridge *c, struct ines_header *header)
{
	c->mirroring = get_mirroring_type(header->flags6);
	if (c->mirroring == INVALID_MIRRORING || c->mirroring == FOUR_SCREEN) {
		return 1;
	}
	c->prg_size = header->prg_rom_size;
	c->chr_size = header->chr_rom_size;
	c->mapper_id = (header->flags6 >> 4) | (header->flags7 & 0xF0);
	return 0;
}

static int
init_mapper(cartridge *c)
{
	switch (c->mapper_id) {
	case MAPPER_NROM:
		mapper0_init(&c->mapper_state.m0, c->prg, c->chr, c->prg_ram, c->prg_size, c->chr_size);
		return 0;
	case MAPPER_SXROM:
		mapper1_init(&c->mapper_state.m1, c->prg, c->chr, c->prg_ram, c->prg_size, c->chr_size);
		return 0;
	case MAPPER_UXROM:
		mapper2_init(&c->mapper_state.m2, c->prg, c->chr, c->prg_size, c->chr_size);
		return 0;
	case MAPPER_CNROM:
		mapper3_init(&c->mapper_state.m3, c->prg, c->chr, c->prg_size, c->chr_size);
		return 0;
	case MAPPER_TXROM:
		mapper4_init(&c->mapper_state.m4, c->prg, c->chr, c->prg_ram, c->prg_size, c->chr_size, c->mirroring);
		return 0;
	case MAPPER_AXROM:
		mapper7_init(&c->mapper_state.m7, c->prg, c->chr, c->prg_size, c->chr_size);
		return 0;
	case MAPPER_PXROM:
		mapper9_init(&c->mapper_state.m9, c->prg, c->chr, c->prg_ram, c->prg_size, c->chr_size);
		return 0;
	default:
		fprintf(stderr, "ERROR: UNSUPPORTED MAPPER: %d\n", c->mapper_id);
		return 1;
	}
}

static uint8_t*
load_block(uint64_t size)
{
	return calloc(1, size);
}

static uint8_t*
load_block_from_file(FILE *rom, uint64_t size)
{
	uint8_t *block = load_block(size);
	if (block == NULL) {
		return NULL;
	}
	if (fread(block, 1, size, rom) != size) {
		free(block);
		return NULL;
	}
	return block;
}

static int
load_payload(FILE *rom, cartridge *c, const struct ines_header *h)
{
	uint64_t prg_bytes = (uint64_t)h->prg_rom_size * PRG_ROM_BANK_SIZE;
	uint64_t chr_bytes = h->chr_rom_size ? (uint64_t)h->chr_rom_size * CHR_ROM_BANK_SIZE : CHR_RAM_BANK_SIZE;

	if (has_trainer(h->flags6)) {
		if (skip_trainer(rom) != 0) {
			fprintf(stderr, "ERROR: TRAINER SKIP FAILED!\n");
			return 1;
		}
	}

	c->prg = load_block_from_file(rom, prg_bytes);
	if (c->prg == NULL) {
		fprintf(stderr, "ERROR: PRG ALLOCATION FAILED!\n");
		return 1;
	}

	c->prg_ram = load_block(0x2000);
	if (c->prg_ram == NULL) {
		fprintf(stderr, "ERROR: PRG_RAM ALLOCATION FAILED!\n");
		return 1;
	}

	if (h->chr_rom_size != 0) {
		c->chr = load_block_from_file(rom, chr_bytes);
	} else {
		c->chr = load_block(chr_bytes);
	}

	if (c->chr == NULL) {
		fprintf(stderr, "ERROR: CHR ALLOCATION FAILED!\n");
		return 1;
	}

	return 0;
}

static void
print_rom_info(cartridge *c)
{
	printf("INFO: MAPPER: %d\n", c->mapper_id);
}

static int
read_ines_header(FILE *rom, struct ines_header *header)
{
	if (fread(header, 1, sizeof(*header), rom) != sizeof(*header)) {
		return 1;
	}
	if (!is_valid_ines_tag(header->magic)) {
		return 1;
	}
	return 0;
}

cartridge
cartridge_create(const char *path)
{
	cartridge c = { .invalid = 1 };
	struct ines_header header;
	FILE *rom = fopen(path, "rb");

	if (rom == NULL) {
		fprintf(stderr, "ERROR: ROM NOT OPENED!\n");
		return c;
	}

	if (read_ines_header(rom, &header) != 0) {
		fprintf(stderr, "ERROR: INVALID INES HEADER!\n");
		goto fail;
	}

	if (apply_header(&c, &header) != 0) {
		goto fail;
	}

	if (load_payload(rom, &c, &header) != 0) {
		goto fail;
	}

	if (init_mapper(&c) != 0) {
		goto fail;
	}

	c.invalid = 0;
	print_rom_info(&c);
	goto done;

fail:
	cartridge_free(&c);

done:
	fclose(rom);
	return c;
}

mirroring_type
cartridge_get_mirroring(const cartridge *c)
{
	switch (c->mapper_id) {
	case MAPPER_SXROM:
		return mapper1_get_mirroring(&c->mapper_state.m1);
	case MAPPER_TXROM:
		return mapper4_get_mirroring(&c->mapper_state.m4);
	case MAPPER_AXROM:
		return mapper7_get_mirroring(&c->mapper_state.m7);
	case MAPPER_PXROM:
		return mapper9_get_mirroring(&c->mapper_state.m9);
	default:
		return c->mirroring;
	}
}

int
cartridge_is_irq_pending(const cartridge *c)
{
	if (c->mapper_id == MAPPER_TXROM) {
		return mapper4_is_irq_pending(&c->mapper_state.m4);
	}
	return 0;
}

void cartridge_notify_a12(cartridge *c, uint16_t addr)
{
	if (c->mapper_id == MAPPER_TXROM) {
		mapper4_a12_update(&c->mapper_state.m4, addr);
	}
}

uint8_t
cartridge_read(cartridge *c, uint16_t addr)
{
	switch (c->mapper_id) {
	case MAPPER_NROM:
		return mapper0_read(&c->mapper_state.m0, addr);
	case MAPPER_SXROM:
		return mapper1_read(&c->mapper_state.m1, addr);
	case MAPPER_UXROM:
		return mapper2_read(&c->mapper_state.m2, addr);
	case MAPPER_CNROM:
		return mapper3_read(&c->mapper_state.m3, addr);
	case MAPPER_TXROM:
		return mapper4_read(&c->mapper_state.m4, addr);
	case MAPPER_AXROM:
		return mapper7_read(&c->mapper_state.m7, addr);
	case MAPPER_PXROM:
		return mapper9_read(&c->mapper_state.m9, addr);
	default: /* should never occur */
		return 0;
	}
}

void
cartridge_write(cartridge *c, uint16_t addr, uint8_t val, uint64_t cycle)
{
	switch (c->mapper_id) {
	case MAPPER_NROM:
		mapper0_write(&c->mapper_state.m0, addr, val);
		break;
	case MAPPER_SXROM:
		mapper1_write(&c->mapper_state.m1, addr, val, cycle);
		break;
	case MAPPER_UXROM:
		mapper2_write(&c->mapper_state.m2, addr, val);
		break;
	case MAPPER_CNROM:
		mapper3_write(&c->mapper_state.m3, addr, val);
		break;
	case MAPPER_TXROM:
		mapper4_write(&c->mapper_state.m4, addr, val);
		break;
	case MAPPER_AXROM:
		mapper7_write(&c->mapper_state.m7, addr, val);
		break;
	case MAPPER_PXROM:
		mapper9_write(&c->mapper_state.m9, addr, val);
		break;
	default: /* should never occur */
		break;
	}
}

void
cartridge_free(cartridge *c)
{
	free(c->prg);
	free(c->chr);
	free(c->prg_ram);

	c->prg = NULL;
	c->chr = NULL;
	c->prg_ram = NULL;
}
