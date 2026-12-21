#include <stdint.h>

#include "ines.h"
#include "mapper9.h"

enum {
	CHR_BANK_MASK = 0x1F,
	PRG_BANK_MASK = 0x0F
};

enum {
	CHR_BANK_SIZE = 0x1000,
	PRG_BANK_SIZE = 0x2000
};

static uint8_t chr_read(mapper_pxrom *, uint16_t);
static uint8_t get_chr_bank(const mapper_pxrom *, uint16_t);
static uint8_t get_prg_bank(const mapper_pxrom *, uint16_t);
static uint8_t prg_ram_read(const mapper_pxrom *, uint16_t);
static void prg_ram_write(mapper_pxrom *, uint16_t, uint8_t);
static uint8_t prg_read(const mapper_pxrom *, uint16_t);
static void prg_write(mapper_pxrom *, uint16_t, uint8_t);
static void update_latches(mapper_pxrom *, uint16_t);

static inline uint32_t chr_offset(uint8_t bank) { return bank * CHR_BANK_SIZE; }
static inline uint32_t prg_offset(uint8_t bank) { return bank * PRG_BANK_SIZE; }

static uint8_t
chr_read(mapper_pxrom *m, uint16_t addr)
{
	uint8_t bank = get_chr_bank(m, addr);
	uint16_t bank_offset = (uint16_t)(addr % CHR_BANK_SIZE);
	uint8_t val = m->chr[chr_offset(bank) + bank_offset];
	update_latches(m, addr);
	return val;
}

static uint8_t
get_chr_bank(const mapper_pxrom *m, uint16_t addr)
{
	if (addr < 0x1000) {
		return m->latch_lo ? m->chr_lo_bank_fe : m->chr_lo_bank_fd;
	}
	return m->latch_hi ? m->chr_hi_bank_fe : m->chr_hi_bank_fd;
}

static uint8_t
get_prg_bank(const mapper_pxrom *m, uint16_t addr)
{
	uint8_t bank_8k_count = (uint8_t)(m->prg_size * 2);

	if (addr < 0xA000) {
		return m->prg_bank;
	}
	if (addr < 0xC000) {
		return bank_8k_count - 3;
	}
	if (addr < 0xE000) {
		return bank_8k_count - 2;
	}
	return bank_8k_count - 1;
}

static uint8_t
prg_ram_read(const mapper_pxrom *m, uint16_t addr)
{
	return m->prg_ram[addr - 0x6000];
}

static void
prg_ram_write(mapper_pxrom *m, uint16_t addr, uint8_t val)
{
	m->prg_ram[addr - 0x6000] = val;
}

static uint8_t
prg_read(const mapper_pxrom *m, uint16_t addr)
{
	uint8_t bank = get_prg_bank(m, addr);
	uint16_t bank_offset = (uint16_t)(addr % PRG_BANK_SIZE);
	return m->prg[prg_offset(bank) + bank_offset];
}

static void
prg_write(mapper_pxrom *m, uint16_t addr, uint8_t val)
{
	switch (addr & 0xF000) {
	case 0xA000:
		m->prg_bank = val & PRG_BANK_MASK;
		break;
	case 0xB000:
		m->chr_lo_bank_fd = val & CHR_BANK_MASK;
		break;
	case 0xC000:
		m->chr_lo_bank_fe = val & CHR_BANK_MASK;
		break;
	case 0xD000:
		m->chr_hi_bank_fd = val & CHR_BANK_MASK;
		break;
	case 0xE000:
		m->chr_hi_bank_fe = val & CHR_BANK_MASK;
		break;
	case 0xF000:
		m->mirroring = (val & 0x01) ? HORIZONTAL_MIRRORING : VERTICAL_MIRRORING;
		break;
	}
}

static void
update_latches(mapper_pxrom *m, uint16_t addr)
{
	if (addr == 0x0FD8) {
		m->latch_lo = 0;
	}
	if (addr == 0x0FE8) {
		m->latch_lo = 1;
	}
	if (addr >= 0x1FD8 && addr <= 0x1FDF) {
		m->latch_hi = 0;
	}
	if (addr >= 0x1FE8 && addr <= 0x1FEF) {
		m->latch_hi = 1;
	}
}

void
mapper9_init(mapper_pxrom *m, uint8_t *prg, uint8_t *chr, uint8_t *prg_ram,
	 uint8_t prg_size, uint8_t chr_size)
{
	m->prg = prg;
	m->chr = chr;
	m->prg_ram = prg_ram;
	m->prg_size = prg_size;
	m->chr_size = chr_size;

	m->prg_bank = 0;

	m->chr_lo_bank_fd = 0;
	m->chr_lo_bank_fe = 0;
	m->chr_hi_bank_fd = 0;
	m->chr_hi_bank_fe = 0;

	m->latch_lo = 0;
	m->latch_hi = 0;

	m->mirroring = VERTICAL_MIRRORING;
}

mirroring_type
mapper9_get_mirroring(const mapper_pxrom *m)
{
	return m->mirroring;
}

uint8_t
mapper9_read(mapper_pxrom *m, uint16_t addr)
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
mapper9_write(mapper_pxrom *m, uint16_t addr, uint8_t val)
{
	if (addr >= 0x6000 && addr < 0x8000) {
		prg_ram_write(m, addr, val);
	} else if (addr >= 0x8000) {
		prg_write(m, addr, val);
	}
}
