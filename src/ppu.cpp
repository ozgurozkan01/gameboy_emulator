#include "../include/ppu.h"

PPU::PPU() noexcept : total_cycle(0) {}

void PPU::tick(uint8_t cycle) noexcept {
    total_cycle += cycle;    
}
