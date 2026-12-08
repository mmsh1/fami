#ifndef NES_MAPPER2_H
#define NES_MAPPER2_H

#include <stdint.h>

typedef struct {
	uint8_t *prg;
	uint8_t *chr;
	uint8_t *prg_ram;
	uint8_t prg_size;
	uint8_t chr_size;

	uint8_t prg_bank;
} mapper_uxrom;

void mapper2_init(mapper_uxrom *, uint8_t *, uint8_t *, uint8_t *, uint8_t, uint8_t);
uint8_t mapper2_read(const mapper_uxrom *, uint16_t);
void mapper2_write(mapper_uxrom *, uint16_t, uint8_t);

#endif /* NES_MAPPER2_H */
