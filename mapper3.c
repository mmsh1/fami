#include <stdint.h>

#include "mapper3.h"

enum {
	CHR_BANK_SIZE = 0x2000,
	PRG_BANK_SIZE = 0x4000
};

static uint8_t chr_read(const mapper_cnrom *, uint16_t);
static void chr_write(mapper_cnrom *, uint16_t, uint8_t);
static uint8_t prg_read(const mapper_cnrom *, uint16_t);
static void select_chr_bank(mapper_cnrom *, uint8_t);

static inline int has_chr_ram(const mapper_cnrom *m) { return m->chr_size == 0; }

static uint8_t
chr_read(const mapper_cnrom *m , uint16_t addr)
{
	return m->chr[m->chr_bank * CHR_BANK_SIZE + addr];
}

static void
chr_write(mapper_cnrom *m, uint16_t addr, uint8_t val)
{
	if (!has_chr_ram(m)) {
		return;
	}
	m->chr[addr] = val;
}

static uint8_t
prg_read(const mapper_cnrom *m, uint16_t addr)
{
	uint32_t prg_size_bytes = m->prg_size * PRG_BANK_SIZE;
	uint32_t offset = (addr - 0x8000) % prg_size_bytes;
	return m->prg[offset];
}

static void
select_chr_bank(mapper_cnrom *m, uint8_t val)
{
	if (!has_chr_ram(m)) {
		m->chr_bank = val % m->chr_size;
	}
}

void
mapper3_init(mapper_cnrom *m, uint8_t *prg, uint8_t *chr, uint8_t *prg_ram,
	uint8_t prg_size, uint8_t chr_size)
{
	m->prg = prg;
	m->chr = chr;
	m->prg_ram = prg_ram;
	m->prg_size = prg_size;
	m->chr_size = chr_size;
	m->chr_bank = 0;
}

uint8_t
mapper3_read(const mapper_cnrom *m, uint16_t addr)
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
mapper3_write(mapper_cnrom *m, uint16_t addr, uint8_t val)
{
	if (addr < 0x2000) {
		chr_write(m, addr, val);
	}
	if (addr >= 0x8000) {
		select_chr_bank(m, val);
	}
}
