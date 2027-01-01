#include "bus.h"

static inline uint16_t ppu_addr(uint16_t addr) { return 0x2000 + addr % 8; }

void
bus_init(bus *b, apu *apu, cpu *cpu, ppu *ppu, uint8_t *ram, controller *controller, cartridge *rom)
{
	b->apu = apu;
	b->cpu = cpu;
	b->ppu = ppu;
	b->ram = ram;
	b->controller = controller;
	b->rom = rom;
}

void bus_apu_reset(bus *b)                           { apu_reset(b->apu, b); }
void bus_apu_set_buffer_length(bus *b, uint64_t val) { apu_set_buffer_length(b->apu, val); }
void bus_apu_tick(bus *b)                            { apu_tick(b->apu); }

mirroring_type bus_cartridge_get_mirroring(bus *b)           { return cartridge_get_mirroring(b->rom); }
void bus_cartridge_notify_a12(bus *b, uint16_t addr)         { cartridge_notify_a12(b->rom, addr); }
uint8_t bus_cartridge_read(bus *b, uint16_t addr)            { return cartridge_read(b->rom, addr); }
void bus_cartridge_write(bus *b, uint16_t addr, uint8_t val) { cartridge_write(b->rom, addr, val, bus_cpu_get_total_cycles(b)); }

uint64_t bus_cpu_get_total_cycles(bus *b)              { return cpu_get_total_cycles(b->cpu); }
void bus_cpu_reset(bus *b)                             { cpu_reset(b->cpu, b); }
void bus_cpu_add_stall_cycles(bus *b, uint64_t cycles) { cpu_add_stall_cycles(b->cpu, cycles); }
void bus_cpu_set_stall_cycles(bus *b, uint64_t cycles) { cpu_set_stall_cycles(b->cpu, cycles); }
void bus_cpu_tick(bus *b)                              { cpu_tick(b->cpu); }
void bus_cpu_trigger_nmi(bus *b)                       { cpu_trigger_nmi(b->cpu); }

int bus_is_irq_pending(bus *b) { return apu_is_irq_pending(b->apu) || cartridge_is_irq_pending(b->rom); }

int bus_ppu_get_frame_ready_flag(bus *b)    { return ppu_get_frame_ready_flag(b->ppu); }
void bus_ppu_unset_frame_ready_flag(bus *b) { ppu_unset_frame_ready_flag(b->ppu); }
void bus_ppu_reset(bus *b)                  { ppu_reset(b->ppu, b); }
void bus_ppu_tick(bus *b)                   { ppu_tick(b->ppu); }

uint8_t
bus_read(bus *b, uint16_t addr)
{
	if (addr < 0x2000)  { return b->ram[addr % 0x800]; }
	if (addr < 0x4000)  { return ppu_read(b->ppu, ppu_addr(addr)); }
	if (addr == 0x4014) { return b->cpu->open_bus; }
	if (addr == 0x4015) { return apu_read(b->apu, addr)  | (b->cpu->open_bus & 0x20); }
	if (addr == 0x4016) { return (controller_read(b->controller) & 0x1F) | (b->cpu->open_bus & 0xE0); } /* TODO: wrap */
	if (addr == 0x4017) { return b->cpu->open_bus; }
	if (addr >= 0x6000) { return cartridge_read(b->rom, addr); }
	return b->cpu->open_bus;
}

void
bus_write(bus *b, uint16_t addr, uint8_t val)
{
	if (addr < 0x2000)       { b->ram[addr % 0x800] = val; }
	else if (addr < 0x4000)  { ppu_write(b->ppu, ppu_addr(addr), val); }
	else if (addr < 0x4014)  { apu_write(b->apu, addr, val); }
	else if (addr == 0x4014) { ppu_write(b->ppu, addr, val); }
	else if (addr == 0x4015) { apu_write(b->apu, addr, val); }
	else if (addr == 0x4016) { controller_write(b->controller, val); }
	else if (addr == 0x4017) { apu_write(b->apu, addr, val); }
	else if (addr >= 0x6000) { cartridge_write(b->rom, addr, val, bus_cpu_get_total_cycles(b)); }
}
