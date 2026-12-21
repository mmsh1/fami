#ifndef NES_GFX_H
#define NES_GFX_H

#include <stdint.h>

void gfx_destroy(void);
void gfx_draw_frame(const uint32_t *);
void gfx_init(void);
int gfx_should_exit(void);
void gfx_poll_controller(uint8_t *);
void gfx_set_target_fps(int);

#endif /* NES_GFX_H */
