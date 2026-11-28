#include "../include/cartridge.h"

#include <fstream>
#include <filesystem>
#include <unordered_map>

static const std::unordered_map<std::string_view, std::string_view> new_licensee_map = {
        { "00", "None" },
        { "01", "Nintendo Research & Development 1" },
        { "08", "Capcom" },
        { "13", "EA (Electronic Arts)" },
        { "18", "Hudson Soft" },
        { "19", "B-AI" },
        { "20", "KSS" },
        { "22", "Planning Office WADA" },
        { "24", "PCM Complete" },
        { "25", "San-X" },
        { "28", "Kemco" },
        { "29", "SETA Corporation" },
        { "30", "Viacom" },
        { "31", "Nintendo" },
        { "32", "Bandai" },
        { "33", "Ocean Software/Acclaim Entertainment" },
        { "34", "Konami" },
        { "35", "HectorSoft" },
        { "37", "Taito" },
        { "38", "Hudson Soft" },
        { "39", "Banpresto" },
        { "41", "Ubi Soft" },
        { "42", "Atlus" },
        { "44", "Malibu Interactive" },
        { "46", "Angel" },
        { "47", "Bullet-Proof Software" },
        { "49", "Irem" },
        { "50", "Absolute" },
        { "51", "Acclaim Entertainment" },
        { "52", "Activision" },
        { "53", "Sammy USA Corporation" },
        { "54", "Konami" },
        { "55", "Hi Tech Expressions" },
        { "56", "LJN" },
        { "57", "Matchbox" },
        { "58", "Mattel" },
        { "59", "Milton Bradley Company" },
        { "60", "Titus Interactive" },
        { "61", "Virgin Games Ltd." },
        { "64", "Lucasfilm Games" },
        { "67", "Ocean Software" },
        { "69", "EA (Electronic Arts)" },
        { "70", "Infogrames" },
        { "71", "Interplay Entertainment" },
        { "72", "Broderbund" },
        { "73", "Sculptured Software" },
        { "75", "The Sales Curve Limited" },
        { "78", "THQ" },
        { "79", "Accolade" },
        { "80", "Misawa Entertainment" },
        { "83", "LOZC G." },
        { "86", "Tokuma Shoten" },
        { "87", "Tsukuda Original" },
        { "91", "Chunsoft Co." },
        { "92", "Video System" },
        { "93", "Ocean Software/Acclaim Entertainment" },
        { "95", "Varie" },
        { "96", "Yonezawa/S'Pal" },
        { "97", "Kaneko" },
        { "99", "Pack-In-Video" },
        { "9H", "Bottom Up" },
        { "A4", "Konami (Yu-Gi-Oh!)" },
        { "BL", "MTO" },
        { "DK", "Kodansha" }
    };

static const std::unordered_map<uint8_t, std::string_view> old_licensee_map = {
        { 0x00, "None" },
        { 0x01, "Nintendo" },
        { 0x08, "Capcom" },
        { 0x09, "HOT-B" },
        { 0x0A, "Jaleco" },
        { 0x0B, "Coconuts Japan" },
        { 0x0C, "Elite Systems" },
        { 0x13, "EA (Electronic Arts)" },
        { 0x18, "Hudson Soft" },
        { 0x19, "ITC Entertainment" },
        { 0x1A, "Yanoman" },
        { 0x1D, "Japan Clary" },
        { 0x1F, "Virgin Games Ltd." },
        { 0x24, "PCM Complete" },
        { 0x25, "San-X" },
        { 0x28, "Kemco" },
        { 0x29, "SETA Corporation" },
        { 0x30, "Infogrames" },
        { 0x31, "Nintendo" },
        { 0x32, "Bandai" },
        { 0x33, "Use New Licensee Code" },
        { 0x34, "Konami" },
        { 0x35, "HectorSoft" },
        { 0x38, "Capcom" },
        { 0x39, "Banpresto" },
        { 0x3C, "Entertainment Interactive" },
        { 0x3E, "Gremlin" },
        { 0x41, "Ubi Soft" },
        { 0x42, "Atlus" },
        { 0x44, "Malibu Interactive" },
        { 0x46, "Angel" },
        { 0x47, "Spectrum HoloByte" },
        { 0x49, "Irem" },
        { 0x4A, "Virgin Games Ltd." },
        { 0x4D, "Malibu Interactive" },
        { 0x4F, "U.S. Gold" },
        { 0x50, "Absolute" },
        { 0x51, "Acclaim Entertainment" },
        { 0x52, "Activision" },
        { 0x53, "Sammy USA Corporation" },
        { 0x54, "GameTek" },
        { 0x55, "Park Place" },
        { 0x56, "LJN" },
        { 0x57, "Matchbox" },
        { 0x59, "Milton Bradley Company" },
        { 0x5A, "Mindscape" },
        { 0x5B, "Romstar" },
        { 0x5C, "Naxat Soft" },
        { 0x5D, "Tradewest" },
        { 0x60, "Titus Interactive" },
        { 0x61, "Virgin Games Ltd." },
        { 0x67, "Ocean Software" },
        { 0x69, "EA (Electronic Arts)" },
        { 0x6E, "Elite Systems" },
        { 0x6F, "Electro Brain" },
        { 0x70, "Infogrames" },
        { 0x71, "Interplay Entertainment" },
        { 0x72, "Broderbund" },
        { 0x73, "Sculptured Software" },
        { 0x75, "The Sales Curve Limited" },
        { 0x78, "THQ" },
        { 0x79, "Accolade" },
        { 0x7A, "Triffix Entertainment" },
        { 0x7C, "MicroProse" },
        { 0x7F, "Kemco" },
        { 0x80, "Misawa Entertainment" },
        { 0x83, "LOZC G." },
        { 0x86, "Tokuma Shoten" },
        { 0x8B, "Bullet-Proof Software" },
        { 0x8C, "Vic Tokai Corp." },
        { 0x8E, "Ape Inc." },
        { 0x8F, "I'Max" },
        { 0x91, "Chunsoft Co." },
        { 0x92, "Video System" },
        { 0x93, "Tsubaraya Productions" },
        { 0x95, "Varie" },
        { 0x96, "Yonezawa/S'Pal" },
        { 0x97, "Kemco" },
        { 0x99, "Arc" },
        { 0x9A, "Nihon Bussan" },
        { 0x9B, "Tecmo" },
        { 0x9C, "Imagineer" },
        { 0x9D, "Banpresto" },
        { 0x9F, "Nova" },
        { 0xA1, "Hori Electric" },
        { 0xA2, "Bandai" },
        { 0xA4, "Konami" },
        { 0xA6, "Kawada" },
        { 0xA7, "Takara" },
        { 0xA9, "Technos Japan" },
        { 0xAA, "Broderbund" },
        { 0xAC, "Toei Animation" },
        { 0xAD, "Toho" },
        { 0xAF, "Namco" },
        { 0xB0, "Acclaim Entertainment" },
        { 0xB1, "ASCII Corporation or Nexsoft" },
        { 0xB2, "Bandai" },
        { 0xB4, "Square Enix" },
        { 0xB6, "HAL Laboratory" },
        { 0xB7, "SNK" },
        { 0xB9, "Pony Canyon" },
        { 0xBA, "Culture Brain" },
        { 0xBB, "Sunsoft" },
        { 0xBD, "Sony Imagesoft" },
        { 0xBF, "Sammy Corporation" },
        { 0xC0, "Taito" },
        { 0xC2, "Kemco" },
        { 0xC3, "Square" },
        { 0xC4, "Tokuma Shoten" },
        { 0xC5, "Data East" },
        { 0xC6, "Tonkin House" },
        { 0xC8, "Koei" },
        { 0xC9, "UFL" },
        { 0xCA, "Ultra Games" },
        { 0xCB, "VAP, Inc." },
        { 0xCC, "Use Corporation" },
        { 0xCD, "Meldac" },
        { 0xCE, "Pony Canyon" },
        { 0xCF, "Angel" },
        { 0xD0, "Taito" },
        { 0xD1, "SOFEL (Software Engineering Lab)" },
        { 0xD2, "Quest" },
        { 0xD3, "Sigma Enterprises" },
        { 0xD4, "ASK Kodansha Co." },
        { 0xD6, "Naxat Soft" },
        { 0xD7, "Copya System" },
        { 0xD9, "Banpresto" },
        { 0xDA, "Tomy" },
        { 0xDB, "LJN" },
        { 0xDD, "Nippon Computer Systems" },
        { 0xDE, "Human Ent." },
        { 0xDF, "Altron" },
        { 0xE0, "Jaleco" },
        { 0xE1, "Towa Chiki" },
        { 0xE2, "Yutaka" },
        { 0xE3, "Varie" },
        { 0xE5, "Epoch" },
        { 0xE7, "Athena" },
        { 0xE8, "Asmik Ace Entertainment" },
        { 0xE9, "Natsume" },
        { 0xEA, "King Records" },
        { 0xEB, "Atlus" },
        { 0xEC, "Epic/Sony Records" },
        { 0xEE, "IGS" },
        { 0xF0, "A Wave" },
        { 0xF3, "Extreme Entertainment" },
        { 0xFF, "LJN" }
    };

bool Cartridge::load_rom(std::string path) noexcept{
    namespace fs = std::filesystem;

    if (!fs::exists(path)) {
        std::cerr << "[CARTRIDGE ERROR]: File does not exist: " << path << std::endl;
        return false;
    }

    size_t file_size = fs::file_size(path);

    if (file_size < 0x150) {
        std::cerr << "[CARTRIDGE ERROR]: ROM size too small!\n";
        return false;
    }

    std::ifstream rom(path, std::ios::binary);
    
    if (!rom.is_open()) {
        std::cerr << "[CARTRIDGE ERROR]: ROM file could not be opened!\n";
        return false;
    }

    rom_data.resize(file_size);
    if (!rom.read(reinterpret_cast<char*>(rom_data.data()), file_size)) {
        std::cerr << "[CARTRIDGE ERROR]: ROM could not be read!\n";
        return false;
    }

    std::cout << "SUCCESSFULLY: " << path << " (" << file_size << " bayt) loaded.\n\n";
    
    parse_header();
    
    if (!verify_rom_size()) {
        std::cerr << "[CARTRIDGE ERROR]: ROM size verification failed, aborting load!\n";
        return false;
    }

    print_header();

    size_t ram_size_bytes = resolve_ram_size(ram_size);
    if (ram_size_bytes > 0) {
        ram_data.resize(ram_size_bytes, 0x00);
    }

    mbc = resolve_mbc(cartridge_type, rom_data, ram_data);
    if (!mbc) {
        return false;
    }

    return true;
}

void Cartridge::parse_header() noexcept {
    rom_size         = static_cast<RomSize>(rom_data[cartridge_header::rom_size]);
    ram_size         = static_cast<RamSize>(rom_data[cartridge_header::ram_size]);
    cgb_flag         = static_cast<CgbSupport>(rom_data[cartridge_header::cgb_flag]);
    cartridge_type   = static_cast<CartridgeType>(rom_data[cartridge_header::cartridge_type]);
    destination_code = static_cast<DestinationCode>(rom_data[cartridge_header::destination_code]);

    sgb_flag         = rom_data[cartridge_header::sgb_flag];
    version_number   = rom_data[cartridge_header::version_number];
    header_checksum  = rom_data[cartridge_header::header_checksum];
}

void Cartridge::print_header() noexcept {
    std::cout << std::endl;
    std::cout << "========================================\n";
    std::cout << "         GAME BOY ROM HEADER INFO       \n";
    std::cout << "========================================\n";
    std::cout << "Game Title          : " << resolve_title() << "\n";
    std::cout << "Game Version        : " << resolve_version_number() << "\n";
    std::cout << "License             : " << resolve_license_code() << "\n";
    std::cout << "Cartridge Type      : " << cartridge_type_to_string() << "\n";
    std::cout << "ROM Size            : " << rom_to_string() << "\n";
    std::cout << "RAM Size            : " << ram_to_string() << "\n";
    std::cout << "Destination Code    : " << destination_code_to_string() << "\n";
    std::cout << "CGB Support (Color) : " << cgb_support_to_string() << "\n";
    std::cout << "SGB Support (Super) : " << support_sgb() << "\n";
    std::cout << "Header Checksum     : " << header_checksum_valid() << "\n";
    std::cout << "========================================\n";
    std::cout << std::endl;
}

std::string Cartridge::resolve_title() {
    // Classic GameBoy (DMG)                    => 0x0134 - 0x0143 (16)
    // GameBoy Color (CGB)                      => 0x0134 - 0x0142 (15)
    // New License and Manufacturer Code Period => 0x0134 - 0x013E (11)
    title.reserve(16);

    for (size_t i = 0; i < 16; i++) {
        char c = static_cast<char>(rom_data[cartridge_header::title + i]);
        
        if (c == '\0') {
            break; 
        }
        
        if (std::isprint(static_cast<unsigned char>(c))) {
            title += c;
        }
    }

    return title;

}

std::string_view Cartridge::header_checksum_valid() const noexcept {
    uint8_t checksum = 0;

    uint16_t title_address = cartridge_header::title;
    uint16_t rom_version_address = cartridge_header::version_number;

    for (uint16_t address = title_address; address <= rom_version_address; address++) {
        checksum = checksum - rom_data[address] - 1;
    }

    return (checksum == header_checksum ? "Valid" : "Invalid");
}

std::string_view Cartridge::cartridge_type_to_string() const noexcept {
    switch (cartridge_type) {
        case CartridgeType::rom_only:                       return "ROM ONLY";
        case CartridgeType::mbc1:                           return "MBC1";
        case CartridgeType::mbc1_ram:                       return "MBC1+RAM";
        case CartridgeType::mbc1_ram_battery:               return "MBC1+RAM+BATTERY";
        case CartridgeType::mbc2:                           return "MBC2";
        case CartridgeType::mbc2_battery:                   return "MBC2+BATTERY";
        case CartridgeType::rom_ram:                        return "ROM+RAM";
        case CartridgeType::rom_ram_battery:                return "ROM+RAM+BATTERY";
        case CartridgeType::mmm01:                          return "MMM01";
        case CartridgeType::mmm01_ram:                      return "MMM01+RAM";
        case CartridgeType::mmm01_ram_battery:              return "MMM01+RAM+BATTERY";
        case CartridgeType::mbc3_timer_battery:             return "MBC3+TIMER+BATTERY";
        case CartridgeType::mbc3_timer_ram_battery:         return "MBC3+TIMER+RAM+BATTERY";
        case CartridgeType::mbc3:                           return "MBC3";
        case CartridgeType::mbc3_ram:                       return "MBC3+RAM";
        case CartridgeType::mbc3_ram_battery:               return "MBC3+RAM+BATTERY";
        case CartridgeType::mbc5:                           return "MBC5";
        case CartridgeType::mbc5_ram:                       return "MBC5+RAM";
        case CartridgeType::mbc5_ram_battery:               return "MBC5+RAM+BATTERY";
        case CartridgeType::mbc5_rumble:                    return "MBC5+RUMBLE";
        case CartridgeType::mbc5_rumble_ram:                return "MBC5+RUMBLE+RAM";
        case CartridgeType::mbc5_rumble_ram_battery:        return "MBC5+RUMBLE+RAM+BATTERY";
        case CartridgeType::mbc6:                           return "MBC6";
        case CartridgeType::mbc7_sensor_rumble_ram_battery: return "MBC7+SENSOR+RUMBLE+RAM+BATTERY";
        case CartridgeType::pocket_camera:                  return "POCKET CAMERA";
        case CartridgeType::bandai_tama5:                   return "BANDAI TAMA5";
        case CartridgeType::huc3:                           return "HuC3";
        case CartridgeType::huc1_ram_battery:               return "HuC1+RAM+BATTERY";
        default:                                            return "Unknown Cartridge Type";
    }
}

std::string_view Cartridge::rom_to_string() const noexcept {
    switch (rom_size) {
        case RomSize::kb_32:  return "32 KiB (2 banks)";
        case RomSize::kb_64:  return "64 KiB (4 banks)";
        case RomSize::kb_128: return "128 KiB (8 banks)";
        case RomSize::kb_256: return "256 KiB (16 banks)";
        case RomSize::kb_512: return "512 KiB (32 banks)";
        case RomSize::mb_1:   return "1 MiB (64 banks)";
        case RomSize::mb_2:   return "2 MiB (128 banks)";
        case RomSize::mb_4:   return "4 MiB (256 banks)";
        case RomSize::mb_8:   return "8 MiB (512 banks)";
        case RomSize::mb_1_1: return "1.1 MiB (72 banks)";
        case RomSize::mb_1_2: return "1.2 MiB (80 banks)";
        case RomSize::mb_1_5: return "1.5 MiB (96 banks)";
        default:              return "Unknown ROM Size";
    }
}

std::string_view Cartridge::ram_to_string() const noexcept {
    switch (ram_size) {
        case RamSize::none:   return "None";
        case RamSize::unused: return "Unused";
        case RamSize::kb_8:   return "8 KiB (1 bank)";
        case RamSize::kb_32:  return "32 KiB (4 banks)";
        case RamSize::kb_128: return "128 KiB (16 banks)";
        case RamSize::kb_64:  return "64 KiB (8 banks)";
        default:              return "Unknown RAM Size";
    }
}

std::string_view Cartridge::cgb_support_to_string() const noexcept {
    switch (cgb_flag) {
        case CgbSupport::cgb_compatible: return "CGB Compatible (Backward Compatible)";
        case CgbSupport::cgb_only:       return "CGB Only (Just Color)";
        case CgbSupport::dmg_only:
        default:                         return "DMG Only (Classic)";
    }
}

std::string_view Cartridge::destination_code_to_string() const noexcept {
    switch (destination_code) {
        case DestinationCode::japan:     return "Japan (and possibly overseas)";
        case DestinationCode::non_japan: return "Non-Japan (Overseas)";
        default:                         return "Unknown Destination";
    }
}

std::string_view Cartridge::support_sgb() const noexcept {
    return sgb_flag == 0x03 ? "SUPPORTED" : "NOT SUPPORTED";
}

std::string Cartridge::resolve_license_code() {
    uint8_t license_code = rom_data[cartridge_header::old_license_code];

    if (license_code == 0x33)
    {
        char new_license_code[3] = {
            static_cast<char>(rom_data[cartridge_header::new_license_code]),
            static_cast<char>(rom_data[cartridge_header::new_license_code + 1]),
            '\0',
        };

        char manufacturer_code[5] = {
            static_cast<char>(rom_data[cartridge_header::manufacturer_code]),
            static_cast<char>(rom_data[cartridge_header::manufacturer_code + 1]),
            static_cast<char>(rom_data[cartridge_header::manufacturer_code + 2]),
            static_cast<char>(rom_data[cartridge_header::manufacturer_code + 3]),
            '\0',
        };

        auto it = new_licensee_map.find(new_license_code);

        std::string new_license = (it != new_licensee_map.end()) ? std::string(it->second) : "Unknown";
        std::string manufacturer = manufacturer_code;
        
        return new_license + " (" + manufacturer + ")";
    }
    
    auto it = old_licensee_map.find(license_code);
    std::string old_license = (it != old_licensee_map.end()) ? std::string(it->second) : "Unknown";

    return old_license + " (No Manufacturer Code)";
}

std::string Cartridge::resolve_version_number(){
    return "Revision " + std::to_string(version_number);
}

bool Cartridge::verify_rom_size() const noexcept {
    static const std::unordered_map<RomSize, size_t> expected_bytes = {
        { RomSize::kb_32,  32   * 1024 },
        { RomSize::kb_64,  64   * 1024 },
        { RomSize::kb_128, 128  * 1024 },
        { RomSize::kb_256, 256  * 1024 },
        { RomSize::kb_512, 512  * 1024 },
        { RomSize::mb_1,   1024 * 1024 },
        { RomSize::mb_2,   2048 * 1024 },
        { RomSize::mb_4,   4096 * 1024 },
        { RomSize::mb_8,   8192 * 1024 },
    };

    auto it = expected_bytes.find(rom_size);

    if (it == expected_bytes.end()) {
        std::cerr << "[CARTRIDGE ERROR]: Unknown ROM size code, cannot verify file size!\n";
        return false;
    }

    if (rom_data.size() < it->second) {
        std::cerr << "[CARTRIDGE ERROR]: File size (" << rom_data.size()
                   << " bytes) is smaller than the ROM size declared in header ("
                   << it->second << " bytes)!\n";
        return false;
    }

    std::cout << "[CARTRIDGE INFO]: File size (" << rom_data.size()
               << " bytes) matches expected ROM size (" << it->second
               << " bytes), VERIFIED SUCCESSFULLY !\n";
    return true;
}

std::size_t Cartridge::resolve_ram_size(RamSize ram_size) const noexcept {
    switch (ram_size) {
        case RamSize::none:   return 0;
        case RamSize::kb_8:   return 8192;
        case RamSize::kb_32:  return 32768;
        case RamSize::kb_64:  return 65536;
        case RamSize::kb_128: return 131072;
        default:              return 0;
    }
}

std::unique_ptr<MBC> Cartridge::resolve_mbc(CartridgeType cartridge_type, std::vector<uint8_t>& rom_data, std::vector<uint8_t>& ram_data) const noexcept {
    switch (cartridge_type) {
        case CartridgeType::rom_only:
            return std::make_unique<MBC0>(rom_data, ram_data);

        case CartridgeType::mbc1:
        case CartridgeType::mbc1_ram:
        case CartridgeType::mbc1_ram_battery:
            return std::make_unique<MBC1>(rom_data, ram_data);

        case CartridgeType::mbc3_timer_battery:
        case CartridgeType::mbc3_timer_ram_battery:
        case CartridgeType::mbc3:
        case CartridgeType::mbc3_ram:
        case CartridgeType::mbc3_ram_battery:
            return std::make_unique<MBC3>(rom_data, ram_data);

        default:
            std::cerr << "[CARTRIDGE ERROR]: UNSUPPORTED MBC Type: "
                      << static_cast<int>(cartridge_type) << std::endl;
            return nullptr;
    }
}

void Cartridge::write_mbc_register(uint16_t address, uint8_t value) noexcept {
    if (mbc != nullptr) {
        mbc->write_mbc_register(address, value);
    }
}

uint8_t Cartridge::read_rom(uint16_t address) const noexcept {
    if (mbc != nullptr) {
        return mbc->read_rom(address);
    }
    return 0xFF;
}

void Cartridge::write_ram(uint16_t address, uint8_t value) noexcept {
    if (mbc != nullptr) {
        mbc->write_ram(address, value);
    }
}

uint8_t Cartridge::read_ram(uint16_t address) const noexcept {
    if (mbc != nullptr) {
        return mbc->read_ram(address);
    }
    return 0xFF;
}

std::string Cartridge::get_title() const noexcept {
    return title;
} 
