#ifndef MMU_H
#define MMU_H

#include <iostream>
#include <stdint.h>
#include <string>
#include <array>

class IO;
class PPU;
class Timer;
class Cartridge;
class InterruptController;

class MMU {
public:

    explicit MMU(InterruptController &interrupt_controller, Cartridge &cartridge, Timer &timer, PPU &ppu, IO &io) noexcept;

    void write(uint16_t address, uint8_t value) noexcept;
    [[nodiscard]] uint8_t read(uint16_t address) noexcept;

    [[nodiscard]] uint8_t read_for_dma(uint16_t address) const noexcept;

    std::array<uint8_t, 0x2000> wram{};
private:
    IO &io;
    PPU &ppu;
    Timer &timer;
    Cartridge &cartridge;
    InterruptController &interrupt_controller;

    std::array<uint8_t, 0x7f>   hram{};
};

#endif