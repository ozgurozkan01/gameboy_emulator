#include "../../include/mbc/mbc0.h"

MBC0::MBC0(const std::vector<uint8_t>& rom_ref, std::vector<uint8_t>& ram_ref) noexcept
    : rom(rom_ref), ram(ram_ref) {}
    
uint8_t MBC0::read_rom(uint16_t address) const noexcept {
    if (address >= rom.size()) {
        return 0xFF;
    }
    return rom[address];
}

void MBC0::write_rom(uint16_t address, uint8_t value) noexcept {
}

uint8_t MBC0::read_ram(uint16_t address) const noexcept {
    if (ram.empty()) {
        return 0xFF;
    }

    uint32_t offset_address = address - 0xA000;

    if (offset_address >= ram.size()) {
        return 0xFF;
    }

    return ram[offset_address];
}

void MBC0::write_ram(uint16_t address, uint8_t value) noexcept {
    if (ram.empty()) {
        return;
    }

    uint32_t offset_address = address - 0xA000;

    if (offset_address < ram.size()) {
        ram[offset_address] = value;
    }
}