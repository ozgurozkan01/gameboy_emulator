#ifndef IO_H
#define IO_H

#include <stdint.h>

class PPU;
class Timer;
class Joypad;
class InterruptController;

class IO {
public:
    explicit IO(InterruptController &interrupt_controller, Joypad &joypad, Timer &timer, PPU &ppu) noexcept;

    [[nodiscard]] uint8_t read(uint16_t address) const noexcept;
    void write(uint16_t address, uint8_t value) noexcept;
private:

    PPU &ppu;
    Timer &timer;
    Joypad &joypad;
    InterruptController &interrupt_controller;

    uint8_t serial_transfer_data;
    uint8_t serial_transfer_control;
};

#endif