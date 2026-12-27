# Fami

This is yet another NES emulator written in C.
I tried to make it both cycle accurate and as simple and readable as possible.
It was not created to compete with mature and time-tested
implementations (like Mesen, PuNES or Nestopia) but rather as my own
attempt to understand the structure of NES and present it in the most
understandable way.

## Building on Linux

Raylib is statically linked so you don't need any dependencies other than C compiler.
GCC, Clang or TCC will work.

```sh
make
```

Run it with a ROM path:

```sh
./fami path/to/rom.nes
```

You can also set the window scale manually:

```sh
./fami -s 3 path/to/rom.nes
```

## Screenshots
<p align="center">
  <img src="screenshots/BattleCity.png" alt="Battle City" width="400">
</p>

### Battletoads Double Dragon
<p align="center">
  <img src="screenshots/BattletoadsDoubleDragon.png" alt="Battletoads Double Dragon" width="400">
</p>

### Chip 'n Dale
<p align="center">
  <img src="screenshots/ChipNDale.png" alt="Chip 'n Dale" width="400">
</p>

### Duck Tales
<p align="center">
  <img src="screenshots/DuckTales.png" alt="Duck Tales" width="400">
</p>

### Darkwing Duck
<p align="center">
  <img src="screenshots/DarkwingDuck.png" alt="Darkwing Duck" width="400">
</p>

## TODO

- [ ] Implement mapper5 (MMC5) to run [BX3D](https://www.bxfoundry.com/bx3d/) when it gets released.
- [ ] Some accuracy tests still fail.
- [ ] Still have some glitches in mapper 4 games.

## Sources

### Documentation and references

- javidx9's [NES emulator series](https://www.youtube.com/playlist?list=PLrOv9FMX8xJHqMvSGB_9G9nZZ_4IgteYf) (inspiration and some key concepts were taken from here).
- [Nesdev](https://www.nesdev.org/) (I can't imagine how to implement such a project without this).
- Useful information about opcode implementation:
  - [6502 Instruction Set](https://www.masswerk.at/6502/6502_instruction_set.html)
  - [6502 Illegal Opcodes](https://www.masswerk.at/nowgobang/2021/6502-illegal-opcodes)
  - [6502 Opcodes](https://www.6502.org/tutorials/6502opcodes.html)
- [A lot of useful information about NES emulation](https://emudev.de/) (and some other platforms).
- [A huge set of test ROMs](https://github.com/christopherpow/nes-test-roms) for debugging all NES components.
- [Many in-depth tests](https://github.com/100thCoin/AccuracyCoin) for debugging complex accuracy-related issues (I fixed a ton of bugs thanks to this).
- [PuNES](https://github.com/punesemu/punes) — one of the most accurate open source emulators.
- [Nestopia](https://nestopia.sourceforge.net/) — another one of the most accurate open source emulators.
