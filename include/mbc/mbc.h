#ifndef MBC_H
#define MBC_H

#include <cstdint>
#include <cstddef>
#include <vector>

class MBC{
public:
    virtual ~MBC() = default;

    [[nodiscard]] virtual uint8_t read_rom(uint16_t address) const noexcept = 0;
    virtual void write_mbc_register(uint16_t address, uint8_t value) noexcept = 0;

    [[nodiscard]] virtual uint8_t read_ram(uint16_t address) const noexcept = 0;
    virtual void write_ram(uint16_t address, uint8_t value) noexcept = 0;

protected:
    MBC(const std::vector<uint8_t> &rom, std::vector<uint8_t> &ram) noexcept : rom(rom), ram(ram) {}

    static constexpr size_t ROM_BANK_SIZE = 0x4000;
    static constexpr size_t RAM_BANK_SIZE = 0x2000;

    [[nodiscard]] size_t rom_bank_count() const noexcept { return rom.size() / ROM_BANK_SIZE; }
    [[nodiscard]] size_t ram_bank_count() const noexcept { return ram.size() / RAM_BANK_SIZE; }

    const std::vector<uint8_t> &rom;
    std::vector<uint8_t> &ram;
};

#endif