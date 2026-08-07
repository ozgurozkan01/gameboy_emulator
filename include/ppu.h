#ifndef PPU_H
#define PPU_H

#include <stdint.h>

class PPU {
public:
    PPU() noexcept;
    void tick(uint8_t cycle) noexcept;

private:
    int total_cycle;
};

#endif