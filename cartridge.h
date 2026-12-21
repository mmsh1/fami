#ifndef NES_CARTRIDGE_H
#define NES_CARTRIDGE_H

#include <stdint.h>

#include "ines.h"
#include "mapper0.h"
#include "mapper1.h"
#include "mapper2.h"
#include "mapper3.h"
#include "mapper4.h"
#include "mapper7.h"
#include "mapper9.h"

typedef struct {
	uint8_t *prg; /* code section */
	uint8_t *chr; /* graphics section */
	uint8_t *prg_ram;
	uint8_t prg_size;
	uint8_t chr_size;
	mirroring_type mirroring;
	int mapper_id;
	int invalid;
	
	union {
		mapper_nrom m0;
		mapper_sxrom m1;
		mapper_uxrom m2;
		mapper_cnrom m3;
		mapper_txrom m4;
		mapper_axrom m7;
		mapper_pxrom m9;
	} mapper_state;
} cartridge;

cartridge cartridge_create(const char *);
void cartridge_free(cartridge *);
mirroring_type cartridge_get_mirroring(const cartridge *);
int cartridge_is_irq_pending(const cartridge *);
void cartridge_notify_a12(cartridge *, uint16_t);
uint8_t cartridge_read(cartridge *, uint16_t);
void cartridge_write(cartridge *, uint16_t, uint8_t, uint64_t);

#endif /* NES_CARTRIDGE_H */
