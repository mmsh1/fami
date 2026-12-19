#include <stdint.h>

#include "mapper7.h"
#include "ines.h"

enum { PRG_BANK_SIZE = 0x8000 };

static uint8_t chr_read(const mapper_axrom *, uint16_t);
static void chr_write(mapper_axrom *, uint16_t, uint8_t);
static uint8_t prg_read(const mapper_axrom *, uint16_t);
static void prg_write(mapper_axrom *, uint8_t);

static inline uint32_t prg_offset(uint8_t bank) { return bank * PRG_BANK_SIZE; }

static inline int has_chr_ram(const mapper_axrom *m) { return m->chr_size == 0; }

static uint8_t
chr_read(const mapper_axrom *m, uint16_t addr)
{
	return m->chr[addr];
}

static void
chr_write(mapper_axrom *m, uint16_t addr, uint8_t val)
{
	if (!has_chr_ram(m)) {
		return;
	}
	m->chr[addr] = val;
}

static uint8_t
prg_read(const mapper_axrom *m, uint16_t addr)
{
	return m->prg[addr - 0x8000 + prg_offset(m->prg_bank)];
}

static void
prg_write(mapper_axrom *m, uint8_t val)
{
	uint8_t bank_count = m->prg_size / 2; /* ines header counts banks of 16KB each, but we need 32KB each */

	if (bank_count == 0) {
		bank_count = 1;
	}

	m->mirroring = (val & 0x10) ? SINGLE_SCREEN_B : SINGLE_SCREEN_A;
	m->prg_bank = (val & 0x7) % bank_count;
}

mirroring_type
mapper7_get_mirroring(const mapper_axrom *m)
{
	return m->mirroring;
}

void
mapper7_init(mapper_axrom *m, uint8_t *prg, uint8_t *chr, uint8_t prg_size,
	uint8_t chr_size)
{
	m->prg = prg;
	m->chr = chr;
	m->prg_size = prg_size;
	m->chr_size = chr_size;
	m->prg_bank = 0;

	m->mirroring = SINGLE_SCREEN_A;
}

uint8_t
mapper7_read(const mapper_axrom *m, uint16_t addr)
{
	if (addr < 0x2000) {
		return chr_read(m, addr);
	}
	if (addr >= 0x8000) {
		return prg_read(m, addr);
	}
	return 0;
}

void
mapper7_write(mapper_axrom *m, uint16_t addr, uint8_t val)
{
	if (addr < 0x2000) {
		chr_write(m, addr, val);
	} else if (addr >= 0x8000) {
		prg_write(m, val);
	}
}
