#include <stdint.h>

#include "mapper4.h"
#include "ines.h"

enum {
	CHR_BANK_SIZE = 0x400,
	PRG_BANK_SIZE = 0x2000
};

static void bank_data_write(mapper_txrom *, uint8_t);
static void bank_select(mapper_txrom *, uint8_t);
static uint8_t chr_read(const mapper_txrom *, uint16_t);
static void chr_write(mapper_txrom *, uint16_t, uint8_t);
static uint32_t get_chr_offset(const mapper_txrom *, uint16_t);
static uint32_t get_prg_offset(const mapper_txrom *, uint16_t);
static uint8_t prg_ram_read(const mapper_txrom *, uint16_t);
static void prg_ram_write(mapper_txrom *, uint16_t, uint8_t);
static void mirroring_select(mapper_txrom *, uint8_t);
static uint8_t prg_read(const mapper_txrom *, uint16_t);
static void prg_write(mapper_txrom *, uint16_t, uint8_t);
static void update_bank_mapping(mapper_txrom *);
static void update_chr_banks(mapper_txrom *);
static void update_prg_banks(mapper_txrom *);

static inline uint8_t get_chr_pair_first_bank(uint8_t reg)  { return (reg / 2) * 2; }
static inline uint8_t get_chr_pair_second_bank(uint8_t reg) { return get_chr_pair_first_bank(reg) + 1; }

static inline int has_chr_ram(const mapper_txrom *m) { return m->chr_size == 0; }

static void
bank_data_write(mapper_txrom *m, uint8_t val)
{
	m->registers[m->curr_reg] = val;
	update_bank_mapping(m);
}

static void
bank_select(mapper_txrom *m, uint8_t val)
{
	m->prg_mode = val & 0x40;
	m->chr_mode = val & 0x80;
	m->curr_reg = val & 0x7;
	update_bank_mapping(m);
}

static uint8_t
chr_read(const mapper_txrom *m, uint16_t addr)
{
	return m->chr[get_chr_offset(m, addr)];
}

static void
chr_write(mapper_txrom *m, uint16_t addr, uint8_t val)
{
	if (!has_chr_ram(m)) {
		return;
	}
	m->chr[get_chr_offset(m, addr)] = val;
}

static uint32_t
get_chr_offset(const mapper_txrom *m, uint16_t addr)
{
	uint16_t slot = addr / CHR_BANK_SIZE;
	uint16_t offset = addr % CHR_BANK_SIZE;
	uint16_t bank = m->chr_bank[slot];
	return bank * CHR_BANK_SIZE + offset;
}

static uint32_t
get_prg_offset(const mapper_txrom *m, uint16_t addr)
{
	uint16_t relative_addr = addr - 0x8000;
	uint16_t slot = relative_addr / PRG_BANK_SIZE;
	uint16_t offset = relative_addr % PRG_BANK_SIZE;
	uint16_t bank = m->prg_bank[slot];
	return bank * PRG_BANK_SIZE + offset;
}

static uint8_t
prg_ram_read(const mapper_txrom *m, uint16_t addr)
{
	return m->prg_ram[addr - 0x6000];
}

static void
prg_ram_write(mapper_txrom *m, uint16_t addr, uint8_t val)
{
	m->prg_ram[addr - 0x6000] = val;
}

static void
mirroring_select(mapper_txrom *m, uint8_t val)
{
	if (m->mirroring == FOUR_SCREEN) {
		return;
	}
	m->mirroring = (val & 0x1) ? VERTICAL_MIRRORING : HORIZONTAL_MIRRORING;
}

static uint8_t
prg_read(const mapper_txrom *m, uint16_t addr)
{
	return m->prg[get_prg_offset(m, addr)];
}

static void
prg_write(mapper_txrom *m, uint16_t addr, uint8_t val)
{
	int is_odd = addr & 1;

	if (addr < 0x8000) {
		prg_ram_write(m, addr, val);
	} else if (addr < 0xA000) { /* TODO: mask with 0xE001 */
		if (is_odd) {
			bank_data_write(m, val);
		} else {
			bank_select(m, val);
		}
	} else if (addr < 0xC000) {
		if (is_odd) {
			/* prg ram protect */
		} else {
			mirroring_select(m, val);
		}
	} else if (addr < 0xE000) {
		if (is_odd) {
			/* irq reload */
		} else {
			/* irq latch */
		}
	} else {
		if (is_odd) {
			/* irq enable */
		} else {
			/* irq disable */
		}
	}
}

static void
update_bank_mapping(mapper_txrom *m)
{
	update_chr_banks(m);
	update_prg_banks(m);
}

static void
update_chr_banks(mapper_txrom *m)
{
	uint16_t bank_count = has_chr_ram(m) ? 8 : m->chr_size * 8;

	if (m->chr_mode) {
		m->chr_bank[0] = m->registers[2] % bank_count;
		m->chr_bank[1] = m->registers[3] % bank_count;
		m->chr_bank[2] = m->registers[4] % bank_count;
		m->chr_bank[3] = m->registers[5] % bank_count;
		m->chr_bank[4] = get_chr_pair_first_bank(m->registers[0]) % bank_count;
		m->chr_bank[5] = get_chr_pair_second_bank(m->registers[0]) % bank_count;
		m->chr_bank[6] = get_chr_pair_first_bank(m->registers[1]) % bank_count;
		m->chr_bank[7] = get_chr_pair_second_bank(m->registers[1]) % bank_count;
	} else {
		m->chr_bank[0] = get_chr_pair_first_bank(m->registers[0]) % bank_count;
		m->chr_bank[1] = get_chr_pair_second_bank(m->registers[0]) % bank_count;
		m->chr_bank[2] = get_chr_pair_first_bank(m->registers[1]) % bank_count;
		m->chr_bank[3] = get_chr_pair_second_bank(m->registers[1]) % bank_count;
		m->chr_bank[4] = m->registers[2] % bank_count;
		m->chr_bank[5] = m->registers[3] % bank_count;
		m->chr_bank[6] = m->registers[4] % bank_count;
		m->chr_bank[7] = m->registers[5] % bank_count;
	}
}

static void
update_prg_banks(mapper_txrom *m)
{
	uint8_t bank_count = m->prg_size * 2;

	if (m->prg_mode) {
		m->prg_bank[0] = bank_count - 2;
		m->prg_bank[1] = m->registers[7] % bank_count;
		m->prg_bank[2] = m->registers[6] % bank_count;
		m->prg_bank[3] = bank_count - 1;
	} else {
		m->prg_bank[0] = m->registers[6] % bank_count;
		m->prg_bank[1] = m->registers[7] % bank_count;
		m->prg_bank[2] = bank_count - 2;
		m->prg_bank[3] = bank_count - 1;
	}
}

uint8_t
mapper4_get_mirroring(const mapper_txrom *m)
{
	return m->mirroring;
}

void
mapper4_init(mapper_txrom *m, uint8_t *prg, uint8_t *chr, uint8_t *prg_ram,
	uint8_t prg_size, uint8_t chr_size, mirroring_type mt)
{
	int i;

	m->prg = prg;
	m->chr = chr;
	m->prg_ram = prg_ram;
	m->prg_size = prg_size;
	m->chr_size = chr_size;

	for (i = 0; i < 8; i++) { m->chr_bank[i] = 0; }
	for (i = 0; i < 4; i++) { m->prg_bank[i] = 0; }
	for (i = 0; i < 8; i++) { m->registers[i] = 0; }

	m->curr_reg = 0;
	m->chr_mode = 0;
	m->prg_mode = 0;

	m->irq_pending = 0;

	m->mirroring = mt;
	update_bank_mapping(m);
}

uint8_t
mapper4_is_irq_pending(const mapper_txrom *m)
{
	return m->irq_pending;
}

uint8_t
mapper4_read(const mapper_txrom *m, uint16_t addr)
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
mapper4_write(mapper_txrom *m, uint16_t addr, uint8_t val)
{
	if (addr < 0x2000) {
		chr_write(m, addr, val);
	} else if (addr >= 0x6000 && addr < 0x8000) {
		prg_ram_write(m, addr, val);
	} else if (addr >= 0x8000) {
		prg_write(m, addr, val);
	}
}
