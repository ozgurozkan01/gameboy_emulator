#include "../../include/mbc/mbc3.h"

MBC3::MBC3(const std::vector<uint8_t>& rom, std::vector<uint8_t>& ram) noexcept
    : MBC(rom, ram),
      last_update(clock::now())
{}

uint8_t MBC3::read_rom(uint16_t address) const noexcept {
    if (address < 0x4000) {
        return address < rom.size() ? rom[address] : 0xFF;
    }

    size_t bank = rom_bank;
    const size_t count = rom_bank_count();
    if (count > 0) {
        bank %= count;
    }

    const size_t index = bank * ROM_BANK_SIZE + (address - 0x4000);
    return index < rom.size() ? rom[index] : 0xFF;
}

void MBC3::write_mbc_register(uint16_t address, uint8_t value) noexcept {
    if (address <= 0x1FFF) {
        ram_rtc_enabled = (value & 0x0F) == 0x0A;
    }
    else if (address <= 0x3FFF) {
        uint8_t bank = value & 0x7F;
        rom_bank = (bank == 0) ? 1 : bank;
    }
    else if (address <= 0x5FFF) {
        if (value <= 0x03 || (value >= 0x08 && value <= 0x0C)) {
            ram_bank_or_rtc = value;
        }
    }
    else {
        if (latch_prev == 0x00 && value == 0x01) {
            update_rtc();
            std::copy(std::begin(rtc), std::end(rtc), std::begin(rtc_latched));
        }
        latch_prev = value;
    }
}

bool MBC3::is_rtc_selected() const noexcept {
    return ram_bank_or_rtc >= 0x08 && ram_bank_or_rtc <= 0x0C;
}

uint8_t MBC3::read_ram(uint16_t address) const noexcept {
    if (!ram_rtc_enabled) {
        return 0xFF;
    }

    if (is_rtc_selected()) {
        return rtc_latched[ram_bank_or_rtc - 0x08];
    }

    if (ram.empty()) {
        return 0xFF;
    }

    size_t bank = ram_bank_or_rtc;
    const size_t count = ram_bank_count();
    if (count > 0) {
        bank %= count;
    }

    const size_t index = bank * RAM_BANK_SIZE + (address - 0xA000);
    return index < ram.size() ? ram[index] : 0xFF;
}

void MBC3::write_ram(uint16_t address, uint8_t value) noexcept {
    if (!ram_rtc_enabled) {
        return;
    }

    if (is_rtc_selected()) {
        update_rtc();

        const uint8_t index = ram_bank_or_rtc - 0x08;
        switch (index) {
            case RTC_S:  rtc[RTC_S]  = value & 0x3F; break;
            case RTC_M:  rtc[RTC_M]  = value & 0x3F; break;
            case RTC_H:  rtc[RTC_H]  = value & 0x1F; break;
            case RTC_DL: rtc[RTC_DL] = value;        break;
            case RTC_DH: rtc[RTC_DH] = value & (DH_DAY_HIGH | DH_HALT | DH_CARRY); break;
            default: break;
        }

        if (index == RTC_S) {
            last_update = clock::now();
        }
        return;
    }

    if (ram.empty()) {
        return;
    }

    size_t bank = ram_bank_or_rtc;
    const size_t count = ram_bank_count();
    if (count > 0) {
        bank %= count;
    }

    const size_t index = bank * RAM_BANK_SIZE + (address - 0xA000);
    if (index < ram.size()) {
        ram[index] = value;
    }
}

void MBC3::update_rtc() noexcept {
    const auto now = clock::now();

    if (rtc[RTC_DH] & DH_HALT) {
        last_update = now;
        return;
    }

    const auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - last_update).count();
    if (elapsed <= 0) {
        return;
    }

    last_update += std::chrono::seconds(elapsed);

    uint64_t carry = static_cast<uint64_t>(elapsed);

    carry += rtc[RTC_S];
    rtc[RTC_S] = static_cast<uint8_t>(carry % 60);
    carry /= 60;

    carry += rtc[RTC_M];
    rtc[RTC_M] = static_cast<uint8_t>(carry % 60);
    carry /= 60;

    carry += rtc[RTC_H];
    rtc[RTC_H] = static_cast<uint8_t>(carry % 24);
    carry /= 24;

    uint64_t days = (static_cast<uint64_t>(rtc[RTC_DH] & DH_DAY_HIGH) << 8) | rtc[RTC_DL];
    days += carry;

    if (days > 0x1FF) {
        rtc[RTC_DH] |= DH_CARRY;
        days &= 0x1FF;
    }

    rtc[RTC_DL] = static_cast<uint8_t>(days & 0xFF);
    rtc[RTC_DH] = static_cast<uint8_t>((rtc[RTC_DH] & ~DH_DAY_HIGH) | ((days >> 8) & DH_DAY_HIGH));
}