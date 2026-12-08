#include <stdint.h>

#include "mapper2.h"

enum { PRG_BANK_SIZE = 0x4000 };

static uint8_t chr_read(const mapper_uxrom *, uint16_t);
static void chr_write(mapper_uxrom *, uint16_t, uint8_t);
static uint8_t get_prg_bank(const mapper_uxrom *, uint16_t);
static uint8_t prg_read(const mapper_uxrom *, uint16_t);
static void prg_write(mapper_uxrom *, uint8_t);

static inline int has_chr_ram(const mapper_uxrom *m) { return m->chr_size == 0; }
static inline uint32_t prg_offset(uint8_t bank) { return bank * PRG_BANK_SIZE; }

static uint8_t
chr_read(const mapper_uxrom *m , uint16_t addr)
{
	return m->chr[addr];
}

static void
chr_write(mapper_uxrom *m, uint16_t addr, uint8_t val)
{
	if (!has_chr_ram(m)) {
		return;
	}
	m->chr[addr] = val;
}

static uint8_t
get_prg_bank(const mapper_uxrom *m, uint16_t addr)
{
	uint8_t is_high_window = addr >= 0xC000;
	if (is_high_window) {
		return m->prg_size - 1;
	}
	return m->prg_bank;
}

static uint8_t
prg_read(const mapper_uxrom *m, uint16_t addr)
{
	uint8_t bank = get_prg_bank(m, addr);

	if (addr >= 0xC000) {
		return m->prg[(addr - 0xC000) + prg_offset(bank)];
	} else {
		return m->prg[(addr - 0x8000) + prg_offset(bank)];
	}
}

static void
prg_write(mapper_uxrom *m, uint8_t val)
{
	m->prg_bank = val % m->prg_size;
}

void
mapper2_init(mapper_uxrom *m, uint8_t *prg, uint8_t *chr, uint8_t *prg_ram,
	uint8_t prg_size, uint8_t chr_size)
{
	m->prg = prg;
	m->chr = chr;
	m->prg_ram = prg_ram;
	m->prg_size = prg_size;
	m->chr_size = chr_size;
	m->prg_bank = 0;
}

uint8_t
mapper2_read(const mapper_uxrom *m, uint16_t addr)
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
mapper2_write(mapper_uxrom *m, uint16_t addr, uint8_t val)
{
	if (addr < 0x2000) {
		chr_write(m, addr, val);
	}
	if (addr >= 0x8000) {
		prg_write(m, val);
	}
}
