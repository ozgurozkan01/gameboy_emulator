#include "../../include/mbc/mbc1.h"
#include <iostream>

namespace {
constexpr size_t ROM_BANK_SIZE = 0x4000;
constexpr size_t RAM_BANK_SIZE = 0x2000;
}

MBC1::MBC1(const std::vector<uint8_t>& rom, std::vector<uint8_t>& ram) noexcept
    : rom(rom), ram(ram) {}

size_t MBC1::rom_bank_count() const noexcept {
    return rom.size() / ROM_BANK_SIZE;
}

size_t MBC1::ram_bank_count() const noexcept {
    return ram.empty() ? 0 : ram.size() / RAM_BANK_SIZE;
}

size_t MBC1::current_rom_bank() const noexcept {
    size_t bank = (static_cast<size_t>(bank2) << 5) | rom_bank_low;
    const size_t count = rom_bank_count();
    if (count > 0) {
        bank %= count;
    }
    return bank;
}

size_t MBC1::current_ram_bank() const noexcept {
    return advanced_banking_mode ? bank2 : 0;
}

uint8_t MBC1::read_rom(uint16_t address) const noexcept {
    size_t bank = 0;
    size_t offset = address;

    if (address < 0x4000) {
        if (advanced_banking_mode) {
            bank = (static_cast<size_t>(bank2) << 5) % (rom_bank_count() > 0 ? rom_bank_count() : 1);
        } else {
            bank = 0;
        }
    } else {
        bank = current_rom_bank();
        offset = address - 0x4000;
    }

    const size_t index = bank * ROM_BANK_SIZE + offset;
    if (index >= rom.size()) {
        return 0xFF;
    }
    return rom[index];
}

void MBC1::write_rom(uint16_t address, uint8_t value) noexcept {
    if (address <= 0x1FFF) {
        ram_enabled = (value & 0x0F) == 0x0A;
    } else if (address <= 0x3FFF) {
        uint8_t bank = value & 0x1F;
        if (bank == 0) {
            bank = 1;
        }
        rom_bank_low = bank;
    } else if (address <= 0x5FFF) {
        bank2 = value & 0x03;
    } else if (address <= 0x7FFF) {
        advanced_banking_mode = (value & 0x01) != 0;
    }
}

uint8_t MBC1::read_ram(uint16_t address) const noexcept {
    if (!ram_enabled || ram.empty()) {
        return 0xFF;
    }

    const size_t bank  = current_ram_bank();
    const size_t index = bank * RAM_BANK_SIZE + (address - 0xA000);
    if (index >= ram.size()) {
        return 0xFF;
    }
    return ram[index];
}

void MBC1::write_ram(uint16_t address, uint8_t value) noexcept {
    if (!ram_enabled || ram.empty()) {
        return;
    }

    const size_t bank  = current_ram_bank();
    const size_t index = bank * RAM_BANK_SIZE + (address - 0xA000);
    if (index < ram.size()) {
        ram[index] = value;
    }
}