#ifndef MBC_H
#define MBC_H

#include <cstdint>

class MBC {
public:
    virtual ~MBC() = default;

    [[nodiscard]] virtual uint8_t read_rom(uint16_t address) const noexcept = 0;
    virtual void write_rom(uint16_t address, uint8_t value) noexcept = 0;
    
    [[nodiscard]] virtual uint8_t read_ram(uint16_t address) const noexcept = 0;
    virtual void write_ram(uint16_t address, uint8_t value) noexcept = 0;
};

#endif