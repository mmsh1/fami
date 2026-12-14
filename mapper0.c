#include <stddef.h>
#include <stdint.h>

#include "mapper0.h"

static uint8_t chr_read(const mapper_nrom *, uint16_t);
static void chr_write(mapper_nrom *, uint16_t, uint8_t);
static uint8_t prg_ram_read(const mapper_nrom *, uint16_t);
static void prg_ram_write(mapper_nrom *, uint16_t, uint8_t);
static uint8_t prg_read(const mapper_nrom *, uint16_t);

static inline uint16_t get_addr_mask(uint8_t prg_size) { return (prg_size > 1) ? 0x7FFF : 0x3FFF; }
static inline int has_chr_ram(const mapper_nrom *m) { return m->chr_size == 0; }

static uint8_t
chr_read(const mapper_nrom *m, uint16_t addr)
{
	return m->chr[addr];
}

static void
chr_write(mapper_nrom *m, uint16_t addr, uint8_t val)
{
	if (!has_chr_ram(m)) {
		return;
	}
	m->chr[addr] = val;
}

static uint8_t
prg_ram_read(const mapper_nrom *m, uint16_t addr)
{
	if (m->prg_ram != NULL) {
		return m->prg_ram[addr - 0x6000];
	}
	return 0;
}

static void
prg_ram_write(mapper_nrom *m, uint16_t addr, uint8_t val)
{
	if (m->prg_ram != NULL) {
		m->prg_ram[addr - 0x6000] = val;
	}
}

static uint8_t
prg_read(const mapper_nrom *m, uint16_t addr)
{
	addr &= get_addr_mask(m->prg_size);
	return m->prg[addr];
}

void
mapper0_init(mapper_nrom *m, uint8_t *prg, uint8_t *chr, uint8_t *prg_ram,
	uint8_t prg_size, uint8_t chr_size)
{
	m->prg = prg;
	m->chr = chr;
	m->prg_ram = prg_ram;
	m->prg_size = prg_size;
	m->chr_size = chr_size;
}

uint8_t
mapper0_read(const mapper_nrom *m, uint16_t addr)
{
	if (addr < 0x2000) {
		return chr_read(m, addr);
	}
	if (addr >= 0x6000 && addr < 0x8000) {
		return prg_ram_read(m, addr);
	}
	if (addr >= 0x8000) {
		return prg_read(m, addr);
	}
	return 0;
}

void
mapper0_write(mapper_nrom *m, uint16_t addr, uint8_t val)
{
	if (addr < 0x2000) {
		chr_write(m, addr, val);
	} else if (addr >= 0x6000 && addr < 0x8000) {
		prg_ram_write(m, addr, val);
	}
}
