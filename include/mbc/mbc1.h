#ifndef MBC1_H
#define MBC1_H

#include "mbc.h"

#include <cstdint>
#include <vector>

class MBC1 : public MBC {
public:
    MBC1(const std::vector<uint8_t>& rom, std::vector<uint8_t>& ram) noexcept;

    [[nodiscard]] uint8_t read_rom(uint16_t address) const noexcept override;
    void write_rom(uint16_t address, uint8_t value) noexcept override;

    [[nodiscard]] uint8_t read_ram(uint16_t address) const noexcept override;
    void write_ram(uint16_t address, uint8_t value) noexcept override;

private:
    const std::vector<uint8_t>& rom;
    std::vector<uint8_t>& ram;

    bool ram_enabled = false;
    bool advanced_banking_mode = false;

    uint8_t rom_bank_low = 1;
    uint8_t bank2 = 0;       

    [[nodiscard]] size_t current_rom_bank() const noexcept;
    [[nodiscard]] size_t current_ram_bank() const noexcept;
    [[nodiscard]] size_t rom_bank_count() const noexcept;
    [[nodiscard]] size_t ram_bank_count() const noexcept;
};

#endif