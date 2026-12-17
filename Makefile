#CFLAGS = -Wall -Wextra -std=c99 -pedantic -g3 -Wconversion -pthread -fsanitize=address -fsanitize=undefined
CFLAGS = -Wall -Wextra -std=c99 -pedantic -g3 -Wconversion -pthread
LIBS = lib/libraylib.a -lm -lpthread
#-Werror

all: options fami

options:
	@echo fami build options:
	@echo "CFLAGS	= $(CFLAGS)"
	@echo "CC	= $(CC)"

%.o: %.c
	$(CC) -c $(CFLAGS) $<

fami: apu.o audio.o bus.o cartridge.o controller.o cpu.o gfx.o ines.o \
	mapper0.o mapper1.o mapper2.o mapper3.o mapper4.o mapper7.o nes.o ppu.o
	$(CC) -o $@ $^ $(LIBS) -fsanitize=address -fsanitize=undefined

clean:
	rm -f fami
	rm -f *.o

.PHONY: all options clean
