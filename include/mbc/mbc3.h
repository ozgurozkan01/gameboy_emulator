#ifndef MBC3_H
#define MBC3_H

#include "mbc.h"

#include <vector>
#include <cstdint>

class MBC3 : public MBC {
public:
    MBC3(const std::vector<uint8_t> &rom, std::vector<uint8_t> &ram) noexcept;

    [[nodiscard]] uint8_t read_rom(uint16_t address) const noexcept override;
    void write_mbc_register(uint16_t address, uint8_t value) noexcept override;

    [[nodiscard]] uint8_t read_ram(uint16_t address) const noexcept override;
    void write_ram(uint16_t address, uint8_t value) noexcept override;
};

#endif