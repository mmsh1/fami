#include <getopt.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "apu.h"
#include "audio.h"
#include "bus.h"
#include "gfx.h"

enum { RAM_SIZE = 0x10000 };

typedef struct {
	apu apu;
	bus bus;
	cpu cpu;
	ppu ppu;
	cartridge rom;
	controller controller;
	uint8_t ram[RAM_SIZE];
} nes;

static void die(const char *, ...);
static void nes_cleanup(nes *);
static void nes_draw(nes *);
static void nes_init(nes *, int);
static int nes_loadrom(nes *, const char *);
static void nes_runloop(nes *);
static int nes_should_exit(void);
static void nes_tick(nes *);

static void
die(const char *errstr, ...)
{
	va_list ap;

	va_start(ap, errstr);
	vfprintf(stderr, errstr, ap);
	va_end(ap);

	exit(EXIT_FAILURE);
}

static void
nes_cleanup(nes *n)
{
	cartridge_free(&n->rom);
	audio_destroy();
	gfx_destroy();
}

static void
nes_draw(nes *n)
{
	int flag = bus_ppu_get_frame_ready_flag(&n->bus);

	if (flag) {
		bus_ppu_unset_frame_ready_flag(&n->bus);
		gfx_draw_frame(n->ppu.frame_buffer);

		audio_write(n->apu.audio_buffer, n->apu.audio_buffer_length);
		bus_apu_set_buffer_length(&n->bus, 0);
	}
}

static void
nes_init(nes *n, int scale)
{
	bus_init(&n->bus, &n->apu, &n->cpu, &n->ppu, n->ram, &n->controller, &n->rom);
	bus_apu_reset(&n->bus);
	bus_cpu_reset(&n->bus);
	bus_ppu_reset(&n->bus);
	gfx_init(scale);
	audio_init(APU_SAMPLE_RATE);

	if (audio_is_ready()) {
		gfx_set_target_fps(0);
	}
}

static int
nes_loadrom(nes *n, const char *path)
{
	n->rom = cartridge_create(path);
	if (n->rom.invalid) {
		fprintf(stderr, "ERROR: INVALID CARTRIDGE!\n");
		return 1;
	}
	return 0;
}

static void
nes_runloop(nes *n)
{
	while (!nes_should_exit()) {
		gfx_poll_controller(&n->controller.buttons);
		nes_tick(n);
		nes_draw(n);
	}
}

static int
nes_should_exit(void)
{
	return gfx_should_exit();
}

static void
nes_tick(nes *n)
{
	bus_apu_tick(&n->bus);
	bus_cpu_tick(&n->bus);

	bus_ppu_tick(&n->bus);
	bus_ppu_tick(&n->bus);
	bus_ppu_tick(&n->bus);
}

int
main(int argc, char **argv)
{
	int opt, scale = 3;
	nes n = {0};

	while ((opt = getopt(argc, argv, "s:")) != -1) {
		switch (opt) {
		case 's':
			scale = atoi(optarg);
			if (scale <= 0 || scale > 5) {
				die("ERROR: INVALID SCALE %s\n", optarg);
			}
			break;
		default:
			die("USAGE: ./fami [-s scale] romfile\n");
		}
	}

	if (optind >= argc) {
		die("USAGE: ./fami [-s scale] romfile\n");
	}

	printf("INFO: LOADING ROM: %s\n", argv[optind]);
	if (nes_loadrom(&n, argv[optind]) != 0) {
		die("ERROR: NES_LOADROM FAILED TO LOAD %s\n", argv[optind]);
	}

	nes_init(&n, scale);
	nes_runloop(&n);
	nes_cleanup(&n);

	return 0;
}
