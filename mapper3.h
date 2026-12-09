#ifndef NES_MAPPER3_H
#define NES_MAPPER3_H

#include <stdint.h>

typedef struct {
	uint8_t *prg;
	uint8_t *chr;
	uint8_t *prg_ram;
	uint8_t prg_size;
	uint8_t chr_size;

	uint8_t chr_bank;
} mapper_cnrom;

void mapper3_init(mapper_cnrom *, uint8_t *, uint8_t *, uint8_t *, uint8_t, uint8_t);
uint8_t mapper3_read(const mapper_cnrom *, uint16_t);
void mapper3_write(mapper_cnrom *, uint16_t, uint8_t);

#endif /* NES_MAPPER3_H */
