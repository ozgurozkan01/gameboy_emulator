#ifndef CARTRIDGE_H
#define CARTRIDGE_H

#include <iostream>
#include <stdint.h>
#include <string>
#include <string_view>
#include <vector>

#include "mbc/mbc0.h"
#include "mbc/mbc1.h"
#include "mbc/mbc3.h"

namespace cartridge_header {
    constexpr uint16_t entry_point          = 0x100;
    constexpr uint16_t logo                 = 0x104;
    constexpr uint16_t title                = 0x134;
    constexpr uint16_t manufacturer_code    = 0x13F;
    constexpr uint16_t cgb_flag             = 0x143;
    constexpr uint16_t new_license_code     = 0x144;
    constexpr uint16_t sgb_flag             = 0x146;
    constexpr uint16_t cartridge_type       = 0x147;
    constexpr uint16_t rom_size             = 0x148;
    constexpr uint16_t ram_size             = 0x149;
    constexpr uint16_t destination_code     = 0x14A;
    constexpr uint16_t old_license_code     = 0x14B;
    constexpr uint16_t version_number       = 0x14C;
    constexpr uint16_t header_checksum      = 0x14D;
};

enum class CartridgeType : uint8_t {
    rom_only                          = 0x00,
    mbc1                              = 0x01,
    mbc1_ram                          = 0x02,
    mbc1_ram_battery                  = 0x03,
    mbc2                              = 0x05,
    mbc2_battery                      = 0x06,
    rom_ram                           = 0x08,
    rom_ram_battery                   = 0x09,
    mmm01                             = 0x0b,
    mmm01_ram                         = 0x0c,
    mmm01_ram_battery                 = 0x0d,
    mbc3_timer_battery                = 0x0f,
    mbc3_timer_ram_battery            = 0x10,
    mbc3                              = 0x11,
    mbc3_ram                          = 0x12,
    mbc3_ram_battery                  = 0x13,
    mbc5                              = 0x19,
    mbc5_ram                          = 0x1a,
    mbc5_ram_battery                  = 0x1b,
    mbc5_rumble                       = 0x1c,
    mbc5_rumble_ram                   = 0x1d,
    mbc5_rumble_ram_battery           = 0x1e,
    mbc6                              = 0x20,
    mbc7_sensor_rumble_ram_battery    = 0x22,
    pocket_camera                     = 0xfc,
    bandai_tama5                      = 0xfd,
    huc3                              = 0xfe,
    huc1_ram_battery                  = 0xff
};

enum class RomSize : uint8_t {
    kb_32   = 0x00,
    kb_64   = 0x01, 
    kb_128  = 0x02, 
    kb_256  = 0x03, 
    kb_512  = 0x04, 
    mb_1    = 0x05, 
    mb_2    = 0x06, 
    mb_4    = 0x07, 
    mb_8    = 0x08, 
    mb_1_1  = 0x52, 
    mb_1_2  = 0x53, 
    mb_1_5  = 0x54  
};

enum class RamSize : uint8_t {
    none    = 0x00,
    unused  = 0x01,
    kb_8    = 0x02,
    kb_32   = 0x03,
    kb_128  = 0x04,
    kb_64   = 0x05
};

enum class CgbSupport : uint8_t {
    dmg_only        = 0x00,
    cgb_compatible  = 0x80,
    cgb_only        = 0xC0
};

enum class DestinationCode : uint8_t {
    japan     = 0x00,
    non_japan = 0x01
};

class Cartridge {
public:
    explicit Cartridge() = default;

    [[nodiscard]] bool load_rom(std::string rom_path) noexcept;

    void write_mbc_register(uint16_t address, uint8_t value) noexcept;
    [[nodiscard]] uint8_t read_rom(uint16_t address) const noexcept;
    
    void write_ram(uint16_t address, uint8_t value) noexcept;
    [[nodiscard]] uint8_t read_ram(uint16_t address) const noexcept;

    [[nodiscard]] std::string get_title() const noexcept; 
private:
    [[nodiscard]] bool verify_rom_size() const noexcept;
    
    [[nodiscard]] std::string_view cartridge_type_to_string() const noexcept;
    [[nodiscard]] std::string_view rom_to_string() const noexcept;
    [[nodiscard]] std::string_view ram_to_string() const noexcept;
    [[nodiscard]] std::string_view cgb_support_to_string() const noexcept;
    [[nodiscard]] std::string_view destination_code_to_string() const noexcept;
    [[nodiscard]] std::string_view support_sgb() const noexcept;
    [[nodiscard]] std::string_view header_checksum_valid() const noexcept;
    [[nodiscard]] std::string resolve_title();
    [[nodiscard]] std::string resolve_license_code();
    [[nodiscard]] std::string resolve_version_number();
    [[nodiscard]] std::size_t resolve_ram_size(RamSize ram_size) const noexcept;
    [[nodiscard]] std::unique_ptr<MBC> resolve_mbc(CartridgeType cartridge_type, std::vector<uint8_t>& rom_data, std::vector<uint8_t>& ram_data) const noexcept;

    void parse_header() noexcept;
    void print_header() noexcept;

    std::unique_ptr<MBC> mbc;
    
    std::vector<uint8_t> rom_data = {};
    std::vector<uint8_t> ram_data = {};
    
    RomSize rom_size{};
    RamSize ram_size{};
    CgbSupport cgb_flag{};
    CartridgeType cartridge_type{};
    DestinationCode destination_code{};

    uint8_t sgb_flag{};
    uint8_t version_number{};
    uint8_t header_checksum{};

    std::string title;
};

#endif