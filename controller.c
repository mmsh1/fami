#include "controller.h"
#include <stdint.h>

static inline uint8_t
get_button_state(uint8_t reg, uint8_t mask)
{
	return (reg & mask) ? 1 : 0;
}

static uint8_t
controller_output(const controller *c)
{
	if (c->latch) {
		return 0x40 | get_button_state(c->buttons, BUTTON_A);
	}

	switch (c->shift) {
	case 0: return 0x40 | get_button_state(c->latched_buttons, BUTTON_A);
	case 1: return 0x40 | get_button_state(c->latched_buttons, BUTTON_B);
	case 2: return 0x40 | get_button_state(c->latched_buttons, BUTTON_SELECT);
	case 3: return 0x40 | get_button_state(c->latched_buttons, BUTTON_START);
	case 4: return 0x40 | get_button_state(c->latched_buttons, BUTTON_UP);
	case 5: return 0x40 | get_button_state(c->latched_buttons, BUTTON_DOWN);
	case 6: return 0x40 | get_button_state(c->latched_buttons, BUTTON_LEFT);
	case 7: return 0x40 | get_button_state(c->latched_buttons, BUTTON_RIGHT);
	}

	return 0x41;
}

uint8_t
controller_read(controller *c)
{
	uint8_t result = controller_output(c);

	if (!c->latch && c->shift < 8) {
		c->shift++;
	}

	return result;
}

void
controller_write(controller *c, uint8_t val)
{
	uint8_t new_latch = val & 1;

	if (c->latch && !new_latch) {
		c->latched_buttons = c->buttons;
	}

	c->latch = new_latch;

	if (c->latch) {
		c->shift = 0;
	}
}

