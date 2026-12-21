#include <stdint.h>

#include "mapper1.h"
#include "ines.h"

enum {
	CHR_BANK_SIZE = 0x1000,
	PRG_BANK_SIZE = 0x4000,
	SHIFT_RESET = 0x10
};

static uint8_t chr_read(const mapper_sxrom *, uint16_t);
static void chr_write(mapper_sxrom *, uint16_t, uint8_t);
static uint8_t get_chr_bank(const mapper_sxrom *, uint16_t);
static uint8_t get_prg_bank(const mapper_sxrom *, uint16_t);
static int prg_ram_enabled(const mapper_sxrom *);
static uint8_t prg_ram_read(const mapper_sxrom *, uint16_t);
static void prg_ram_write(mapper_sxrom *, uint16_t, uint8_t);
static uint8_t prg_read(const mapper_sxrom *, uint16_t);
static void prg_write(mapper_sxrom *, uint16_t, uint8_t, uint64_t);
static void write_reg(mapper_sxrom *, uint16_t, uint8_t);

static inline uint32_t chr_offset(uint8_t bank) { return bank * CHR_BANK_SIZE; }
static inline uint32_t prg_offset(uint8_t bank) { return bank * PRG_BANK_SIZE; }

static inline int get_chr_mode(uint8_t ctrl) { return (ctrl >> 4) & 0x01; }
static inline int get_prg_mode(uint8_t ctrl) { return (ctrl >> 2) & 0x03; }

static inline int has_chr_ram(const mapper_sxrom *m) { return m->chr_size == 0; }

static uint8_t
chr_read(const mapper_sxrom *m, uint16_t addr)
{
	uint8_t bank = get_chr_bank(m, addr);
	uint8_t bank_count = has_chr_ram(m) ? 2 : m->chr_size * 2;

	bank %= bank_count;

	if (addr < CHR_BANK_SIZE) {
		return m->chr[addr + chr_offset(bank)];
	}
	return m->chr[(addr - CHR_BANK_SIZE) + chr_offset(bank)];
}

static void
chr_write(mapper_sxrom *m, uint16_t addr, uint8_t val)
{
	uint8_t bank;
	uint8_t bank_count;

	if (!has_chr_ram(m)) {
		return;
	}

	bank = get_chr_bank(m, addr);
	bank_count = has_chr_ram(m) ? 2 : m->chr_size * 2;

	bank %= bank_count;

	if (addr < CHR_BANK_SIZE) {
		m->chr[addr + chr_offset(bank)] = val;
	} else {
		m->chr[(addr - CHR_BANK_SIZE) + chr_offset(bank)] = val;
	}
}

static uint8_t
get_chr_bank(const mapper_sxrom *m, uint16_t addr)
{
	uint8_t is_high_window = addr >= CHR_BANK_SIZE;
	int mode = get_chr_mode(m->control);

	if (mode == 0) {
		return (m->chr_bank[0] & 0x1E) + is_high_window;
	}
	return is_high_window ? m->chr_bank[1] : m->chr_bank[0];
}

static uint8_t
get_prg_bank(const mapper_sxrom *m, uint16_t addr)
{
	uint8_t is_high_window = addr >= 0xC000;
	int mode = get_prg_mode(m->control);

	switch (mode) {
	case 0:
	case 1:
		return (m->prg_bank & 0x0E) + is_high_window;
	case 2:
		return is_high_window ? m->prg_bank : 0;
	case 3:
	default:
		return is_high_window ? m->prg_size - 1 : m->prg_bank;
	}
}

static int
prg_ram_enabled(const mapper_sxrom *m)
{
	return (m->prg_bank & 0x10) == 0;
}

static uint8_t
prg_ram_read(const mapper_sxrom *m, uint16_t addr)
{
	if (!prg_ram_enabled(m)) {
		return 0;
	}
	return m->prg_ram[addr - 0x6000];
}

static void
prg_ram_write(mapper_sxrom *m, uint16_t addr, uint8_t val)
{
	if (!prg_ram_enabled(m)) {
		return;
	}
	m->prg_ram[addr - 0x6000] = val;
}

static uint8_t
prg_read(const mapper_sxrom *m, uint16_t addr)
{
	uint8_t bank = get_prg_bank(m, addr);
	bank %= m->prg_size;

	if (addr >= 0xC000) {
		return m->prg[(addr - 0xC000) + prg_offset(bank)];
	}
	return m->prg[(addr - 0x8000) + prg_offset(bank)];
}

static void
prg_write(mapper_sxrom *m, uint16_t addr, uint8_t val, uint64_t cycle)
{
	int is_same_cycle = m->last_write_valid && (cycle == m->last_write_cycle);
	int is_next_cycle = m->last_write_valid && (cycle == m->last_write_cycle + 1);

	if (is_same_cycle || is_next_cycle) {
		return;
	}

	m->last_write_cycle = cycle;
	m->last_write_valid = 1;

	if (val & 0x80) {
		m->control |= 0x0C;
		m->shift = SHIFT_RESET;
		m->load_count = 0;
		return;
	}

	m->shift >>= 1;
	m->shift |= (uint8_t)((val & 0x1) << 4);
	m->load_count++;

	if (m->load_count == 5) {
		write_reg(m, addr, m->shift);
		m->shift = SHIFT_RESET;
		m->load_count = 0;
	}
}

static void
write_reg(mapper_sxrom *m, uint16_t addr, uint8_t val)
{
	if (addr <= 0x9FFF) {
		m->control = val;
	} else if (addr >= 0xA000 && addr <= 0xBFFF) {
		m->chr_bank[0] = val;
	} else if (addr >= 0xC000 && addr <= 0xDFFF) {
		m->chr_bank[1] = val;
	} else {
		m->prg_bank = val;
	}
}

mirroring_type
mapper1_get_mirroring(const mapper_sxrom *m)
{
	uint8_t mode = m->control & 0x03;
	switch (mode) {
	case 0:
		return SINGLE_SCREEN_A;
	case 1:
		return SINGLE_SCREEN_B;
	case 2:
		return VERTICAL_MIRRORING;
	case 3:
		return HORIZONTAL_MIRRORING;
	default:
		return 0;
	}
}

void
mapper1_init(mapper_sxrom *m, uint8_t *prg, uint8_t *chr, uint8_t *prg_ram,
	uint8_t prg_size, uint8_t chr_size)
{
	m->prg = prg;
	m->chr = chr;
	m->prg_ram = prg_ram;
	m->prg_size = prg_size;
	m->chr_size = chr_size;

	m->control = 0x0C;
	m->load_count = 0;
	m->shift = SHIFT_RESET;
	m->chr_bank[0] = 0;
	m->chr_bank[1] = 0;
	m->prg_bank = 0;

	m->last_write_cycle = 0;
	m->last_write_valid = 0;
}

uint8_t
mapper1_read(const mapper_sxrom *m, uint16_t addr)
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
mapper1_write(mapper_sxrom *m, uint16_t addr, uint8_t val, uint64_t cycle)
{
	if (addr < 0x2000) {
		chr_write(m, addr, val);
	} else if (addr >= 0x6000 && addr < 0x8000) {
		prg_ram_write(m, addr, val);
	} else if (addr >= 0x8000) {
		prg_write(m, addr, val, cycle);
	}
}
