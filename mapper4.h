#ifndef NES_MAPPER4_H
#define NES_MAPPER4_H

#include <stdint.h>

#include "ines.h"

typedef struct {
	uint8_t *prg;
	uint8_t *chr;
	uint8_t *prg_ram;
	uint8_t prg_size;
	uint8_t chr_size;

	uint8_t chr_bank[8];
	uint8_t prg_bank[4];
	uint8_t registers[8];
	uint8_t curr_reg;
	uint8_t chr_mode;
	uint8_t prg_mode;

	/* TODO: add ram protect */
	int ram_write_enabled;
	int ram_enabled;

	int irq_pending;

	mirroring_type mirroring;
} mapper_txrom;

uint8_t mapper4_get_mirroring(const mapper_txrom *);
void mapper4_init(mapper_txrom *, uint8_t *, uint8_t *, uint8_t *, uint8_t, uint8_t, mirroring_type);
uint8_t mapper4_is_irq_pending(const mapper_txrom *);
uint8_t mapper4_read(const mapper_txrom *, uint16_t);
void mapper4_write(mapper_txrom *, uint16_t, uint8_t);

#endif /* NES_MAPPER4_H */
