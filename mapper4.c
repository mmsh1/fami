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
static void clock_irq(mapper_txrom *);
static uint32_t get_chr_offset(const mapper_txrom *, uint16_t);
static uint32_t get_prg_offset(const mapper_txrom *, uint16_t);
static void irq_disable(mapper_txrom *);
static void irq_reload(mapper_txrom *);
static void irq_set_latch(mapper_txrom *, uint8_t);
static void irq_set_irq(mapper_txrom *);
static uint8_t prg_ram_read(const mapper_txrom *, uint16_t);
static void prg_ram_write(mapper_txrom *, uint16_t, uint8_t);
static void mirroring_select(mapper_txrom *, uint8_t);
static uint8_t prg_read(const mapper_txrom *, uint16_t);
static void prg_write(mapper_txrom *, uint16_t, uint8_t);
static void update_bank_mapping(mapper_txrom *);
static void update_chr_banks(mapper_txrom *);
static void update_prg_banks(mapper_txrom *);
static void update_ram_control(mapper_txrom *, uint8_t);

static inline uint8_t get_chr_pair_first_bank(uint8_t reg)  { return (reg / 2) * 2; }
static inline uint8_t get_chr_pair_second_bank(uint8_t reg) { return get_chr_pair_first_bank(reg) + 1; }

static inline uint8_t wrap_bank(uint8_t bank, uint16_t bank_count) { return (uint8_t)(bank % bank_count); }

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

static void
clock_irq(mapper_txrom *m)
{
	if (m->irq_counter == 0 || m->irq_reload) {
		m->irq_counter = m->irq_latch;
		m->irq_reload = 0;
	} else {
		m->irq_counter--;
	}

	if (m->irq_counter == 0 && m->irq_enabled) {
		m->irq_pending = 1;
	}
}

static uint32_t
get_chr_offset(const mapper_txrom *m, uint16_t addr)
{
	uint16_t slot = addr / CHR_BANK_SIZE;
	uint16_t offset = addr % CHR_BANK_SIZE;
	uint16_t bank = m->chr_bank[slot];
	return (uint32_t)bank * CHR_BANK_SIZE + offset;
}

static uint32_t
get_prg_offset(const mapper_txrom *m, uint16_t addr)
{
	uint16_t relative_addr = addr - 0x8000;
	uint16_t slot = relative_addr / PRG_BANK_SIZE;
	uint16_t offset = relative_addr % PRG_BANK_SIZE;
	uint16_t bank = m->prg_bank[slot];
	return (uint32_t)bank * PRG_BANK_SIZE + offset;
}

static void
irq_disable(mapper_txrom *m)
{
	m->irq_enabled = 0;
	m->irq_pending = 0;
}

static void
irq_reload(mapper_txrom *m)
{
	m->irq_reload = 1;
}

static void
irq_set_latch(mapper_txrom *m, uint8_t val)
{
	m->irq_latch = val;
}

static void
irq_set_irq(mapper_txrom *m)
{
	m->irq_enabled = 1;
}

static uint8_t
prg_ram_read(const mapper_txrom *m, uint16_t addr)
{
	if (m->ram_enabled) {
		return m->prg_ram[addr - 0x6000];
	}
	return 0xFF; /* TODO: investigate */
}

static void
prg_ram_write(mapper_txrom *m, uint16_t addr, uint8_t val)
{
	if (m->ram_enabled && m->ram_enabled_rw) {
		m->prg_ram[addr - 0x6000] = val;
	}
}

static void
mirroring_select(mapper_txrom *m, uint8_t val)
{
	if (m->mirroring == FOUR_SCREEN) {
		return;
	}
	m->mirroring = (val & 0x1) ? HORIZONTAL_MIRRORING : VERTICAL_MIRRORING;
}

static uint8_t
prg_read(const mapper_txrom *m, uint16_t addr)
{
	return m->prg[get_prg_offset(m, addr)];
}

static void
prg_write(mapper_txrom *m, uint16_t addr, uint8_t val)
{
	switch (addr & 0xE001) {
	case 0x8000:
		bank_select(m, val);
		break;
	case 0x8001:
		bank_data_write(m, val);
		break;
	case 0xA000:
		mirroring_select(m, val);
		break;
	case 0xA001:
		update_ram_control(m, val);
		break;
	case 0xC000:
		irq_set_latch(m, val);
		break;
	case 0xC001:
		irq_reload(m);
		break;
	case 0xE000:
		irq_disable(m);
		break;
	case 0xE001:
		irq_set_irq(m);
		break;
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
		m->chr_bank[0] = wrap_bank(m->registers[2], bank_count);
		m->chr_bank[1] = wrap_bank(m->registers[3], bank_count);
		m->chr_bank[2] = wrap_bank(m->registers[4], bank_count);
		m->chr_bank[3] = wrap_bank(m->registers[5], bank_count);
		m->chr_bank[4] = wrap_bank(get_chr_pair_first_bank(m->registers[0]), bank_count);
		m->chr_bank[5] = wrap_bank(get_chr_pair_second_bank(m->registers[0]), bank_count);
		m->chr_bank[6] = wrap_bank(get_chr_pair_first_bank(m->registers[1]), bank_count);
		m->chr_bank[7] = wrap_bank(get_chr_pair_second_bank(m->registers[1]), bank_count);
	} else {
		m->chr_bank[0] = wrap_bank(get_chr_pair_first_bank(m->registers[0]), bank_count);
		m->chr_bank[1] = wrap_bank(get_chr_pair_second_bank(m->registers[0]), bank_count);
		m->chr_bank[2] = wrap_bank(get_chr_pair_first_bank(m->registers[1]), bank_count);
		m->chr_bank[3] = wrap_bank(get_chr_pair_second_bank(m->registers[1]), bank_count);
		m->chr_bank[4] = wrap_bank(m->registers[2], bank_count);
		m->chr_bank[5] = wrap_bank(m->registers[3], bank_count);
		m->chr_bank[6] = wrap_bank(m->registers[4], bank_count);
		m->chr_bank[7] = wrap_bank(m->registers[5], bank_count);
	}
}

static void
update_prg_banks(mapper_txrom *m)
{
	uint8_t bank_count = m->prg_size * 2;

	if (m->prg_mode) {
		m->prg_bank[0] = bank_count - 2;
		m->prg_bank[1] = wrap_bank(m->registers[7], bank_count);
		m->prg_bank[2] = wrap_bank(m->registers[6], bank_count);
		m->prg_bank[3] = bank_count - 1;
	} else {
		m->prg_bank[0] = wrap_bank(m->registers[6], bank_count);
		m->prg_bank[1] = wrap_bank(m->registers[7], bank_count);
		m->prg_bank[2] = bank_count - 2;
		m->prg_bank[3] = bank_count - 1;
	}
}

static void
update_ram_control(mapper_txrom *m, uint8_t val)
{
	m->ram_enabled = (val & 0x80) != 0;
	m->ram_enabled_rw = (val & 0x40) == 0;
}

void
mapper4_a12_update(mapper_txrom *m, uint16_t addr)
{
	uint8_t a12 = (addr & 0x1000) != 0;

	if (m->ppu_a12 == 0 && a12 == 1) {
		clock_irq(m);
	}
	m->ppu_a12 = a12;
}

mirroring_type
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

	m->ram_enabled = 0;
	m->ram_enabled_rw = 0;

	m->irq_latch = 0;
	m->irq_counter = 0;
	m->irq_pending = 0;
	m->irq_reload = 0;
	m->irq_enabled = 0;

	m->ppu_a12 = 0;

	m->mirroring = mt;
	update_bank_mapping(m);
}

int
mapper4_is_irq_pending(const mapper_txrom *m)
{
	return m->irq_pending;
}

uint8_t
mapper4_read(mapper_txrom *m, uint16_t addr)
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
