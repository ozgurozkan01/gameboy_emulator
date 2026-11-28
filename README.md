# Game Boy Emulator

A Nintendo Game Boy (DMG) emulator written from scratch in modern C++, using SDL2 for video and input.

<p align="center">
  <img src="images/test.png" alt="Blargg cpu_instrs: Passed all tests" width="480">
  <br>
  <em>Passes all 11 of Blargg's <code>cpu_instrs</code> tests</em>
</p>

## Screenshots

<table align="center">
  <tr>
    <td align="center">
      <img src="images/zelda.png" alt="Screenshot 1" width="320"><br>
      <em>The Legend of Zelda: Link's Awakening</em>
    </td>
    <td align="center">
      <img src="images/wario-land-2.png" alt="Screenshot 2" width="320"><br>
      <em>Super Mario Land</em>
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="images/adventure-island.png" alt="Screenshot 3" width="320"><br>
      <em>Dr. Mario</em>
    </td>
    <td align="center">
      <img src="images/empire-strikes.png" alt="Screenshot 4" width="320"><br>
      <em>Adventure Island</em>
    </td>
  </tr>
</table>

## About

This project emulates the original Game Boy hardware component by component: CPU, PPU, timer, interrupts, joypad and cartridge memory bank controllers. Each component is modeled after the real hardware behavior documented in [Pan Docs](https://gbdev.io/pandocs/), and the emulator is validated with community test ROMs.

The goal is accuracy and readability: every subsystem lives in its own class, and memory accesses advance the PPU and timer in lockstep with the CPU, so timing-sensitive games run at the correct speed.

## Features

- **CPU (Sharp LR35902):** full instruction set including CB-prefixed opcodes, interrupts, `HALT` and the `EI` delay. Passes Blargg's `cpu_instrs`.
- **PPU:** scanline renderer with background, window and sprites (8x8 and 8x16), scrolling, palettes, sprite priority and STAT / LY=LYC interrupts.
- **Timing:** emulation loop is synchronized to the PPU dot counter (70,224 dots per frame, ~59.73 FPS).
- **Timer and DIV**, **joypad**, **serial output** (test ROM results are printed to the terminal).
- **OAM DMA**.
- **Cartridge header parsing:** title, licensee, cartridge type, ROM/RAM size, CGB/SGB flags and header checksum.
- **Memory Bank Controllers:**
  - ROM only (MBC0)
  - MBC1
  - MBC3, including the real-time clock (RTC) with latch, halt and day-counter overflow

## Building
 
**Requirements:** Windows with [MinGW-w64](https://www.mingw-w64.org/) (`g++`). SDL2 is bundled in `3rdParty/SDL2`, so no separate installation is needed.
 
From the project root:
 
```powershell
g++ .\src\*.cpp .\src\mbc\*.cpp .\debugger\*.cpp -o main -I.\3rdParty\SDL2\include -L.\3rdParty\SDL2\lib -lmingw32 -lSDL2main -lSDL2
```
 
> `SDL2.dll` must be in the same folder as `main.exe` (or on your `PATH`) to run the emulator.
 
## Usage
 
Pass the path of a ROM file as the first argument:
 
```powershell
.\main.exe '.\roms\game-roms\zelda.gb'
```