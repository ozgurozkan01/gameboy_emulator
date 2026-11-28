#ifndef MBC3_H
#define MBC3_H

#include "mbc.h"

#include <chrono>
#include <cstdint>
#include <vector>

class MBC3 : public MBC {
public:
    MBC3(const std::vector<uint8_t>& rom, std::vector<uint8_t>& ram) noexcept;

    [[nodiscard]] uint8_t read_rom(uint16_t address) const noexcept override;
    void write_mbc_register(uint16_t address, uint8_t value) noexcept override;

    [[nodiscard]] uint8_t read_ram(uint16_t address) const noexcept override;
    void write_ram(uint16_t address, uint8_t value) noexcept override;

private:
    using clock = std::chrono::system_clock;

    enum RtcIndex : uint8_t { RTC_S = 0, RTC_M = 1, RTC_H = 2, RTC_DL = 3, RTC_DH = 4 };

    static constexpr uint8_t DH_DAY_HIGH = 0x01;
    static constexpr uint8_t DH_HALT     = 0x40;
    static constexpr uint8_t DH_CARRY    = 0x80;

    [[nodiscard]] bool is_rtc_selected() const noexcept;
    void update_rtc() noexcept;

    bool    ram_rtc_enabled = false;
    uint8_t rom_bank        = 1;
    uint8_t ram_bank_or_rtc = 0;
    uint8_t latch_prev      = 0xFF;

    uint8_t rtc[5]         = {};
    uint8_t rtc_latched[5] = {};
    clock::time_point last_update;
};

#endif