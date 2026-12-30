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

### Accuracy Coin
<p align="center">
  <img src="screenshots/AccuracyCoin.png" alt="Accuracy Coin" width="400">
</p>

## TODO

- [ ] Implement mapper5 (MMC5) to run [BX3D](https://www.bxfoundry.com/bx3d/) when it gets released.
- [ ] Some accuracy tests still fail.
- [ ] Still have some glitches in mapper 4 games.

## Tests results

<details>
<summary>Show test results</summary>

### [nes-test-roms](https://github.com/christopherpow/nes-test-roms)

| Test | Passed | Failed |
|---|:---:|---|
| blargg_nes_cpu_test5/official.nes | ✅ | |
| blargg_nes_cpu_test5/cpu.nes | | 02-immediate: AB ATX #n<br>06-abs_xy: 9C SYA abs, X<br>9E SXA abs, Y |
| blargg_ppu_tests_2005.09.15b/palette_ram.nes | ✅ |  |
| blargg_ppu_tests_2005.09.15b/power_up_palette.nes |  | #2 |
| blargg_ppu_tests_2005.09.15b/sprite_ram.nes | ✅ |  |
| blargg_ppu_tests_2005.09.15b/vbl_clear_time.nes | ✅ |  |
| blargg_ppu_tests_2005.09.15b/vram_access.nes | ✅ |  |
| branch_timing_tests (all) | ✅ | |
| cpu_dummy_reads/cpu_dummy_reads.nes | ✅ | |
| cpu_dummy_writes/cpu_dummy_writes_oam.nes | ✅ | |
| cpu_dummy_writes/cpu_dummy_writes_ppumem.nes | | #10 |
| cpu_exec_space/test_cpu_exec_space_apu.nes | ✅ | |
| cpu_exec_space/test_cpu_exec_space_ppuio.nes | ✅ | |
| cpu_interrupts_v2/1-cli_latency.nes | ✅ | |
| cpu_interrupts_v2/2-nmi_and_brk.nes | ✅ | |
| cpu_interrupts_v2/3-nmi_and_irq.nes | ✅ | |
| cpu_interrupts_v2/4-irq_and_dma.nes | ✅ | |
| cpu_interrupts_v2/5-branch_delays_irq.nes | | FAILED |
| cpu_timing_test6/cpu_timing_test.nes | ✅ | |
| instr_misc/rom_singles/01-abs_x_wrap.nes | ✅ | |
| instr_misc/rom_singles/02-branch_wrap.nes | ✅ | |
| instr_misc/rom_singles/03-dummy_reads.nes | | #10 |
| instr_misc/rom_singles/04-dummy_reads_apu.nes | | #2 |
| instr_test-v3/rom_singles/01-implied.nes | ✅ | |
| instr_test-v3/rom_singles/02-immediate.nes | | AB ATX #n |
| instr_test-v3/rom_singles/03-zero_page.nes | ✅ | |
| instr_test-v3/rom_singles/04-zp_xy.nes | ✅ | |
| instr_test-v3/rom_singles/05-absolute.nes | ✅ | |
| instr_test-v3/rom_singles/06-abs_xy.nes | | 9C SYA abs,X<br>9E SXA abs,Y |
| instr_test-v3/rom_singles/07-ind_x.nes | ✅ | |
| instr_test-v3/rom_singles/08-ind_y.nes | ✅ | |
| instr_test-v3/rom_singles/09-branches.nes | ✅ | |
| instr_test-v3/rom_singles/10-stack.nes | ✅ | |
| instr_test-v3/rom_singles/11-jmp_jsr.nes | ✅ | |
| instr_test-v3/rom_singles/12-rts.nes | ✅ | |
| instr_test-v3/rom_singles/13-rti.nes | ✅ | |
| instr_test-v3/rom_singles/14-brk.nes | ✅ | |
| instr_test-v3/rom_singles/15-special.nes | ✅ | |
| instr_test-v5/rom_singles/01-basics.nes | ✅ | |
| instr_test-v5/rom_singles/02-implied.nes | ✅ | |
| instr_test-v5/rom_singles/03-immediate.nes | | AB ATX #n |
| instr_test-v5/rom_singles/04-zero_page.nes | ✅ | |
| instr_test-v5/rom_singles/05-zp_xy.nes | ✅ | |
| instr_test-v5/rom_singles/06-absolute.nes | ✅ | |
| instr_test-v5/rom_singles/07-abs_xy.nes | | 9C SYA abs,X<br>9E SXA abs,Y |
| instr_test-v5/rom_singles/08-ind_x.nes | ✅ | |
| instr_test-v5/rom_singles/09-ind_y.nes | ✅ | |
| instr_test-v5/rom_singles/10-branches.nes | ✅ | |
| instr_test-v5/rom_singles/11-stack.nes | ✅ | |
| instr_test-v5/rom_singles/12-jmp_jsr.nes | ✅ | |
| instr_test-v5/rom_singles/13-rts.nes | ✅ | |
| instr_test-v5/rom_singles/14-rti.nes | ✅ | |
| instr_test-v5/rom_singles/16-special.nes | ✅ | |
| instr_timing/instr_timing.nes | ✅ | |
| mmc3_irq_tests/1.Clocking.nes | ✅ | |
| mmc3_irq_tests/2.Details.nes | | #7 |
| mmc3_irq_tests/3.A12_clocking.nes | | #5 |
| mmc3_irq_tests/4.Scanline_timing.nes | | #3 |
| mmc3_irq_tests/5.MMC3_rev_A.nes | | #3 |
| mmc3_irq_tests/6.MMC3_rev_B.nes | ✅ | |
| mmc3_tests/1-clocking.nes | ✅ | |
| mmc3_tests/2-details.nes | | #7 |
| mmc3_tests/3-A12_clocking.nes | | #5 |
| mmc3_tests/4-scanline_timing.nes | | #14 |
| mmc3_tests/5-MMC3.nes | ✅ | |
| mmc3_tests/6-MMC6.nes | | #3 |
| mmc3_tests_2/1-clocking.nes | ✅ |  |
| mmc3_tests_2/2-details.nes | | #8 |
| mmc3_tests_2/3-A12_clocking.nes | | #5 |
| mmc3_tests_2/4-scanline_timing.nes | | #14 |
| mmc3_tests_2/5-MMC3.nes | ✅ | |
| mmc3_tests_2/6-MMC3_alt.nes | | #2 |
| mmc5tests_2/mmc5test.nes | | MMC5 not implemented |
| oam_read/oam_read.nes | ✅ | |
| oam_read/oam_stress.nes | | FAILED |
| ppu_read_buffer/test_ppu_read_buffer.nes | | #19 |
| ppu_open_bus/ppu_open_bus.nes | | #3 |
| ppu_vbl_nmi/01-vbl_basics.nes | ✅ |  |
| ppu_vbl_nmi/02-vbl_set_time.nes | ✅ |  |
| ppu_vbl_nmi/03-vbl_clear_time.nes | ✅ |  |
| ppu_vbl_nmi/04-nmi_control.nes | ✅ |  |
| ppu_vbl_nmi/05-nmi_timing.nes | ✅ |  |
| ppu_vbl_nmi/06-suppression.nes | ✅ |  |
| ppu_vbl_nmi/07-nmi_on_timing.nes | | FAILED |
| ppu_vbl_nmi/08-nmi_off_timing.nes | ✅ |  |
| ppu_vbl_nmi/09-even_odd_frames.nes | ✅ |  |
| ppu_vbl_nmi/10-even_odd_timing.nes | | #3 |
| sprdma_and_dmc_dma/sprdma_and_dmc_dma.nes | | FAILED |
| sprdma_and_dmc_dma/sprdma_and_dmc_dma_512.nes | | FAILED |
| sprite_hit_tests_2005.10.05 (all) | ✅ |  |
| sprite_overflow_tests/1.Basics | ✅ |  |
| sprite_overflow_tests/2.Details | | #6 |
| sprite_overflow_tests/3.Timing | | #4 |
| sprite_overflow_tests/4.Obscure | | #7 |
| sprite_overflow_tests/5.Emulator | ✅ |  |
| vbl_nmi_timing (all) | ✅ | |

### [AccuracyCoin](https://github.com/100thCoin/AccuracyCoin)

| Test | Passed | Failed |
|---|:---:|---|
| 1: CPU BEHAVIOR | ✅ |  |
| 2: ADDRESSING MODE WRAPAROUND | ✅ |  |
| 3: UNOFFICIAL INSTRUCTIONS: SLO | ✅ |  |
| 4: UNOFFICIAL INSTRUCTIONS: RLA | ✅ |  |
| 5: UNOFFICIAL INSTRUCTIONS: SRE | ✅ |  |
| 6: UNOFFICIAL INSTRUCTIONS: RRA | ✅ |  |
| 7: UNOFFICIAL INSTRUCTIONS: *AX | ✅ |  |
| 8: UNOFFICIAL INSTRUCTIONS: DCP | ✅ |  |
| 9: UNOFFICIAL INSTRUCTIONS: ISC | ✅ |  |
| 10: UNOFFICIAL INSTRUCTIONS: SH* | 1/6 | **FAIL 7** 93 SHA IND Y<br>**FAIL 7** 9F SHA ABS Y<br>**FAIL 7** 9B SHS ABS Y<br>**FAIL 7** ** SHY ABS X<br>**FAIL 7** 9E SHX ABS Y |
| 11: UNOFFICIAL IMMEDIATES | ✅ |  |
| 12: CPU INTERRUPTS | 2/3 | **FAIL B** INTERRUPT FLAG LATENCY |
| 13: APU REGISTERS AND DMA TESTS | 0/10 | ALL TESTS FAILED |
| 14: APU TESTS | 4/9 | **FAIL 6** FRAME COUNTER IRQ<br>**FAIL J** DELTA MODULATION CHANNEL<br>**FAIL 1** APU REGISTER ACTIVATION<br>**FAIL 4** CONTROLLER STROBING<br>**FAIL 4** CONTROLLER CLOCKING |
| 15: CPU BEHAVIOR 2 | 1/8 | **FAIL 1** INSTRUCTION TIMING<br>**FAIL 2** IMPLIED DUMMY READS<br>**FAIL 2** BRANCH DUMMY READS<br>**FAIL 1** INTERNAL DATA BUS<br>**FAIL 2** DMA LANDING ON WRITE<br>**FAIL 1** DMC RELOAD TIMING<br>**FAIL 1** DMC PLAYBACK RATE |
| 17: PPU BEHAVIOR | 4/5 | **FAIL 5** PPU REGISTER OPEN BUS |
| 18: PPU VBLANK TIMING | 6/7 | **FAIL 1** NMI AT VBLANK END |
| 19: SPRITE EVALUATION | 3/8 | **FAIL 1** $2002 FLAG TIMING<br>**FAIL 4** SUDDENLY RESIZE SPRITE<br>**FAIL 2** ARBITRARY SPRITE ZERO<br>**FAIL 1** MISALIGNED OAM BEHAVIOR<br>**FAIL 2** OAM CORRUPTION |
| 20: PPU MISC | 2/7 | **FAIL 3** ADDRESS $2004 BEHAVIOR<br>**FAIL 1** INC $4014<br>**FAIL 2** $2007 READ W/ RENDERING<br>**FAIL 2** $2004 STRESS TEST<br>**FAIL 2** $2007 STRESS TEST|
| 21: ADVANCED BACKGROUND EVALUATION | 2/5 | **FAIL 3** STALE BG SHIFT REGISTERS<br>**FAIL 2** BG SERIAL IN<br>**FAIL 2** ALE + READ<br>**FAIL 2** HYBRID ADDRESSES |
| 22: ADVANCED SPRITE EVALUATION | 0/4 | ALL TESTS FAILED |

</details>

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
