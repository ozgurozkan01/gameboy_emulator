#ifndef PPU_H
#define PPU_H

#include <stdint.h>
#include <array>

class PPU {
public:
    explicit PPU() noexcept;
    void tick(uint8_t cycle) noexcept;

    void write(uint16_t address, uint8_t value) noexcept;
    [[nodiscard]] uint8_t read(uint16_t address) const noexcept;

    void write_vram(uint16_t address, uint8_t value) noexcept;
    [[nodiscard]] uint8_t read_vram(uint16_t address) const noexcept;

    void write_oam(uint16_t address, uint8_t value) noexcept;
    [[nodiscard]] uint8_t read_oam(uint16_t address) const noexcept;

    [[nodiscard]] uint8_t read_framebuffer(uint8_t row, uint8_t col) const noexcept;

    void fetch_tile_pixels(bool is_window, int row, int col, uint8_t out_pixels[8][8]) const noexcept;

    static constexpr int RESOLUTION_WIDTH  = 160;
    static constexpr int RESOLUTION_HEIGHT = 144;
private:
    void decode_tile(uint16_t address, uint8_t tile_pixels[8][8]) const noexcept;

    [[nodiscard]] uint16_t resolve_tile_data_address(uint8_t tile_index) const noexcept;
    [[nodiscard]] uint16_t resolve_tile_map_address(bool is_window, int row, int col) const noexcept;

    uint8_t lcd_control;

    int total_cycle;

    std::array<uint8_t, 0x2000>  vram{};
    std::array<uint8_t, 0xa0>    oam{};
    std::array<uint8_t, RESOLUTION_WIDTH * RESOLUTION_HEIGHT> framebuffer{};
};

#endif