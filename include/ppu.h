#ifndef PPU_H
#define PPU_H

#include <stdint.h>
#include <array>

class InterruptController;

struct Sprite {
    uint8_t y;
    uint8_t x;
    uint8_t tile_index;
    uint8_t attributes;
    uint8_t oam_index;
};

class PPU {
public:
    explicit PPU(InterruptController &interrupt_controller) noexcept;
    void tick(uint8_t cycle) noexcept;

    void write(uint16_t address, uint8_t value) noexcept;
    [[nodiscard]] uint8_t read(uint16_t address) const noexcept;

    void write_vram(uint16_t address, uint8_t value) noexcept;
    [[nodiscard]] uint8_t read_vram(uint16_t address) const noexcept;

    void write_oam(uint16_t address, uint8_t value) noexcept;
    [[nodiscard]] uint8_t read_oam(uint16_t address) const noexcept;

    [[nodiscard]] uint8_t read_framebuffer(uint8_t row, uint8_t col) const noexcept;
    [[nodiscard]] bool is_ready_to_render() const noexcept;
    
    void set_frame_ready(bool ready) noexcept;
    void render_scanline(uint8_t screen_y) noexcept;

    static constexpr uint8_t RESOLUTION_WIDTH     = 160;
    static constexpr uint8_t RESOLUTION_HEIGHT    = 144;

    enum class Modes : uint8_t {
        horizontal_blank = 0, // mode 0
        vertical_blank   = 1, // mode 1
        oam_scan         = 2, // mode 3
        drawing_pixels   = 3  // mode 4
    }ppu_mode{Modes::oam_scan};

    [[nodiscard]] bool is_lcd_enabled() const noexcept;
    [[nodiscard]] bool is_bg_window_enabled() const noexcept;
    [[nodiscard]] bool is_window_enabled() const noexcept;
    [[nodiscard]] bool is_obj_enabled() const noexcept;
    [[nodiscard]] bool is_tall_sprites_enabled() const noexcept;

    void decode_tile_row(uint16_t address, uint8_t row, uint8_t out_row[8]) const noexcept;
    void fetch_tile_pixel_row(bool is_window, int row, int col, uint8_t pixel_row_in_tile, uint8_t out_row[8]) const noexcept;
    void coincidence_check() noexcept;
    void set_ppu_mode(Modes mode) noexcept;
    void update_lcd_enabled(bool will_be_enabled) noexcept;

    void render_background_line(uint8_t screen_y) noexcept;
    void render_window_line(uint8_t screen_y) noexcept;
    void render_sprite_line(uint8_t screen_y) noexcept;

    uint8_t find_visible_sprites(uint8_t screen_y, Sprite out_sprites[10]) const noexcept;
    void sort_sprites_by_priority(Sprite sprites[10], uint8_t count) const noexcept;
    void draw_sprite(const Sprite& s, uint8_t screen_y) noexcept;

    [[nodiscard]] uint16_t resolve_tile_data_address(uint8_t tile_index) const noexcept;
    [[nodiscard]] uint16_t resolve_tile_map_address(bool is_window, int row, int col) const noexcept;
    [[nodiscard]] uint16_t resolve_cycle_count_by_mode() const noexcept;

    uint8_t apply_palette(uint8_t color_id, uint8_t palette) const noexcept;

    [[nodiscard]] uint64_t get_dot_counter() const noexcept;

    uint8_t lcd_control;
    uint8_t lcd_status;
    uint8_t lyc; // Target Line
    uint8_t ly;  // indicates the current horizontal line
    uint8_t scx;
    uint8_t scy;
    uint8_t bgp;   
    uint8_t obp0;
    uint8_t obp1;
    uint8_t wy;
    uint8_t wx;
    uint8_t window_line;
    
    const uint8_t SPRITE_Y_OFFSET      = 16;
    const uint8_t SPRITE_X_OFFSET      = 8;
    const uint8_t SPRITE_HEIGHT_NORMAL = 8;
    const uint8_t SPRITE_HEIGHT_TALL   = 16;
    const uint8_t MAX_OAM_ENTRIES      = 40;  
    const uint8_t MAX_SPRITES_PER_LINE = 10;
    const uint8_t TILE_MAP_SIZE        = 32;
    const uint8_t TILE_SIZE_BYTES      = 16;
    const uint8_t TILE_LENGHT          = 8;

    bool is_frame_ready;
    int cycle_count;
    uint64_t dot_counter = 0;

    std::array<uint8_t, 0x2000>  vram{};
    std::array<uint8_t, 0xa0>    oam{};
    std::array<uint8_t, RESOLUTION_WIDTH * RESOLUTION_HEIGHT> framebuffer{};

    InterruptController &interrupt_controller;
};

#endif