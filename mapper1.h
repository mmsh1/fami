#ifndef NES_MAPPER1_H
#define NES_MAPPER1_H

#include <stdint.h>

typedef struct {
	uint8_t *prg;
	uint8_t *chr;
	uint8_t *prg_ram;
	uint8_t prg_size;
	uint8_t chr_size;

	uint8_t control;
	uint8_t load_count;
	uint8_t shift;
	uint8_t chr_bank0; /* 4KB bank */
	uint8_t chr_bank1; /* 4KB bank */
	uint8_t prg_bank;  /* 16KB bank */

	uint64_t last_write_cycle;
	uint8_t last_write_valid;
} mapper_sxrom;

uint8_t mapper1_get_mirroring(const mapper_sxrom *);
void mapper1_init(mapper_sxrom *, uint8_t *, uint8_t *, uint8_t *, uint8_t, uint8_t);
uint8_t mapper1_read(const mapper_sxrom *, uint16_t);
void mapper1_write(mapper_sxrom *, uint16_t, uint8_t, uint64_t);

#endif /* NES_MAPPER1_H */
