#ifndef MBC0_H
#define MBC0_H

#include "mbc.h"

#include <vector>
#include <memory>

class MBC0 : public MBC {
public:
    MBC0(const std::vector<uint8_t>& rom_ref, std::vector<uint8_t>& ram_ref) noexcept;

    [[nodiscard]] uint8_t read_rom(uint16_t address) const noexcept override;
    void write_rom(uint16_t address, uint8_t value) noexcept override;

    [[nodiscard]] uint8_t read_ram(uint16_t address) const noexcept override;
    void write_ram(uint16_t address, uint8_t value) noexcept override;

private:
    const std::vector<uint8_t>& rom;
    std::vector<uint8_t>& ram;
};

#endif