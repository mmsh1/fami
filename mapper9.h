#ifndef NES_MAPPER9_H
#define NES_MAPPER9_H

#include <stdint.h>

#include "ines.h"

typedef struct {
	uint8_t *prg;
	uint8_t *chr;
	uint8_t *prg_ram;
	uint8_t prg_size;
	uint8_t chr_size;

	uint8_t prg_bank;

	uint8_t chr_lo_bank_fd;
	uint8_t chr_lo_bank_fe;
	uint8_t chr_hi_bank_fd;
	uint8_t chr_hi_bank_fe;

	int latch_lo; /* 0 = $FD, 1 = $FE */
	int latch_hi; /* 0 = $FD, 1 = $FE */

	mirroring_type mirroring;
} mapper_pxrom;

mirroring_type mapper9_get_mirroring(const mapper_pxrom *);
void mapper9_init(mapper_pxrom *, uint8_t *, uint8_t *, uint8_t *, uint8_t, uint8_t);
uint8_t mapper9_read(mapper_pxrom *, uint16_t);
void mapper9_write(mapper_pxrom *, uint16_t, uint8_t);

#endif /* NES_MAPPER9_H */
