#ifndef NES_MAPPER7_H
#define NES_MAPPER7_H

#include <stdint.h>

#include "ines.h"

typedef struct {
	uint8_t *prg;
	uint8_t *chr;
	uint8_t prg_size;
	uint8_t chr_size;
	uint8_t prg_bank;

	mirroring_type mirroring;
} mapper_axrom;

mirroring_type mapper7_get_mirroring(const mapper_axrom *);
void mapper7_init(mapper_axrom *, uint8_t *, uint8_t *, uint8_t, uint8_t);
uint8_t mapper7_read(const mapper_axrom *, uint16_t);
void mapper7_write(mapper_axrom *, uint16_t, uint8_t);

#endif /* NES_MAPPER7_H */
