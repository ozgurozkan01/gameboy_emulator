#include "../include/ppu.h"
#include "../include/interrupt_controller.h"

#include <algorithm>

/*
    THIS SECTION IS HARD TO UNDERSTAND
    BECAUSE OF THAT I TOOK SOME NOTES CLARIFYING CODES
*/

PPU::PPU(InterruptController &interrupt_controller) noexcept : 
    interrupt_controller(interrupt_controller),

    lcd_control(0x91),
    lcd_status(0x85),
    lyc(0x00),
    ly(0x00),
    scx(0x00),
    scy(0x00),
    cycle_count(0),
    window_line(0),

    is_frame_ready(false)
{}

void PPU::write(uint16_t address, uint8_t value) noexcept {
    if (address == 0xFF40) { update_lcd_enabled(value & 0x80);  lcd_control = value; }
    if (address == 0xFF41) { lcd_status = (lcd_status & 0x07) | (value & 0xF8); } // The CPU cannot write to the first 3 bits of the STAT register, so we protect them.
    if (address == 0xFF42) { scy = value; }
    if (address == 0xFF43) { scx = value; }
    if (address == 0xFF44) { /* LY IS READ ONLY */ }
    if (address == 0xFF45) { lyc = value; coincidence_check(); }
    if (address == 0xFF47) { bgp = value; }
    if (address == 0xFF48) { obp0 = value; }
    if (address == 0xFF49) { obp1 = value; }
    if (address == 0xFF4A) { wy = value; }
    if (address == 0xFF4B) { wx = value; }
}

uint8_t PPU::read(uint16_t address) const noexcept {
    if (address == 0xFF40) { return lcd_control; }
    if (address == 0xFF41) { return lcd_status | 0x80; } // The STAT.7 is not used; therefore, we follow the rule that it must be set to 1 on every read.
    if (address == 0xFF42) { return scy; }
    if (address == 0xFF43) { return scx; }
    if (address == 0xFF44) { return ly; }
    if (address == 0xFF45) { return lyc; }
    if (address == 0xFF47) { return bgp; }
    if (address == 0xFF48) { return obp0; }
    if (address == 0xFF49) { return obp1; }
    if (address == 0xFF4A) { return wy; }
    if (address == 0xFF4B) { return wx; }

    return 0xFF;
}

void PPU::write_vram(uint16_t address, uint8_t value) noexcept {
    vram[address] = value;
}

uint8_t PPU::read_vram(uint16_t address) const noexcept {
    return vram[address];
}

void PPU::write_oam(uint16_t address, uint8_t value) noexcept {
    oam[address] = value;
}

uint8_t PPU::read_oam(uint16_t address) const noexcept {
    return oam[address];
}

void PPU::tick(uint8_t cycle) noexcept {

    /*
        If LCD Control.7 disabled, then hardware in the gameboy cuts the signal (clock)
        reaches to the LCD hardware itself. Because clocks tells the hardware "Trade Now!".
        
        This happens, because CPU and PPU cannot operate on the VRAM at the same time.
        When PPU reads something from VRAM, CPU cannot write any data to it. CPU can just
        write data to the VRAM at limited time that PPU rests.
    */
    if (!is_lcd_enabled())
    {
        return;
    }

    // 1 dot = 1 T-cycle
    cycle_count += cycle;
    uint16_t mode_cycle = resolve_cycle_count_by_mode(); 

    if (cycle_count >= mode_cycle)  {
        cycle_count -= mode_cycle;

        // OAM SCAN - MODE 2
        if (ppu_mode == Modes::oam_scan) {
            set_ppu_mode(Modes::drawing_pixels);
        }

        // V-Blank - MODE 1
        else if (ppu_mode == Modes::vertical_blank) {
            ly++;
            coincidence_check();

            if (ly >= 154)  {
                ly = 0;
                set_ppu_mode(Modes::oam_scan);
            }
        }

        // H-Blank - MODE 0
        else if (ppu_mode == Modes::horizontal_blank) {
            ly++;
            coincidence_check();
            
            if (ly == RESOLUTION_HEIGHT) {
                set_ppu_mode(Modes::vertical_blank);
            }
            else {
                set_ppu_mode(Modes::oam_scan);
            }
        }
        
        // DRAW PIXEL - MODE 3
        else if (ppu_mode == Modes::drawing_pixels) {
            render_scanline(ly);
            set_ppu_mode(Modes::horizontal_blank);
        }
    }
}

void PPU::render_scanline(uint8_t screen_y) noexcept {
    if (!is_bg_window_enabled()) {
        // When the display is disabled the screen is blank, which on DMG is displayed as a white “whiter” than color #0.
        std::fill_n(&framebuffer[screen_y * RESOLUTION_WIDTH], RESOLUTION_WIDTH, 0);
        return;
    }

    render_background_line(screen_y);
    render_window_line(screen_y);
    if (is_obj_enabled()) {
        render_sprite_line(screen_y);
    }
}

void PPU::render_window_line(uint8_t screen_y) noexcept {
    bool window_visible = is_window_enabled() && (wy <= screen_y);

    if (!window_visible) {
        return;
    }

    if (screen_y >= 130) {
        printf("Window drawing at screen_y=%d, WX=%d, WY=%d, window_line=%d\n", screen_y, wx, wy, window_line);
    }
    
    int window_start_x = static_cast<int>(wx) - 7;

    uint8_t tile_row          = window_line / TILE_LENGHT;
    uint8_t pixel_row_in_tile = window_line % TILE_LENGHT;

    for (int screen_x = window_start_x; screen_x < static_cast<int>(RESOLUTION_WIDTH); screen_x++) {
        if (screen_x < 0) continue;

        int window_x = screen_x - window_start_x;
        uint8_t tile_col          = window_x / TILE_LENGHT;
        uint8_t pixel_col_in_tile = window_x % TILE_LENGHT;

        uint8_t pixels[8][8];
        fetch_tile_pixels(true, tile_row, tile_col, pixels);

        framebuffer[screen_y * RESOLUTION_WIDTH + screen_x] = pixels[pixel_row_in_tile][pixel_col_in_tile];
    }

    window_line++;
}

void PPU::render_background_line(uint8_t screen_y) noexcept {
    uint8_t bg_tile_map_y     = screen_y + scy;
    uint8_t tile_row          = bg_tile_map_y / TILE_LENGHT;
    uint8_t pixel_row_in_tile = bg_tile_map_y % TILE_LENGHT;

    uint8_t scx_tile_offset  = scx / TILE_LENGHT;
    uint8_t scx_pixel_offset = scx % TILE_LENGHT;

    for (size_t col = 0; col <= RESOLUTION_WIDTH / TILE_LENGHT; col++)
    {
        uint8_t tile_col = (scx_tile_offset + col) % 32;

        uint8_t pixels[8][8];
        fetch_tile_pixels(false, tile_row, tile_col, pixels);

        for (size_t x = 0; x < TILE_LENGHT; x++)
        {
            int target_x = static_cast<int>(col * TILE_LENGHT + x) - scx_pixel_offset;

            if (target_x < 0 || target_x >= static_cast<int>(RESOLUTION_WIDTH)) {
                continue;
            }

            framebuffer[screen_y * RESOLUTION_WIDTH + target_x] = apply_palette(pixels[pixel_row_in_tile][x], bgp);
        }
    }
}

void PPU::render_sprite_line(uint8_t screen_y) noexcept {
    Sprite visible_sprites[10];
    uint8_t count = find_visible_sprites(screen_y, visible_sprites);

    sort_sprites_by_priority(visible_sprites, count);

    for (int i = 0; i < count; i++) {
        draw_sprite(visible_sprites[i], screen_y);
    }
}

uint8_t PPU::read_framebuffer(uint8_t row, uint8_t col) const noexcept {
    return framebuffer[row * RESOLUTION_WIDTH + col];
}

void PPU::fetch_tile_pixels(bool is_window, int row, int col, uint8_t out_pixels[8][8]) const noexcept {
    /*
        Screen   (20x18 tiles) — this is the area that the physical LCD can display. It is fixed and unchangeable; that is the limit of the hardware itself.
        Tile Map (32x32 tiles) — this is the size of the potential “world” stored in VRAM. It is larger than the screen.

        Two reads are performed from VRAM—from different addresses: first to retrieve the index, and then to retrieve the pixel's own data.
    */

    /*
        It determines which map address blog to use.

        first  -> $9800-$9BFF  (lcdc.3/6 = 0)
        second -> $9C00-$9FFF  (lcdc.3/6 = 1)
    */
    uint16_t map_address = resolve_tile_map_address(is_window, row, col);
    
    // Within the selected tile map address block, the tile_index corresponding to the relevant row and column is read from VRAM.
    uint8_t tile_index = read_vram(map_address);
    // We still don't have a pixel value; we need to determine the address where the 8x8 data for the tile is stored in encoded form based on the index. 
    uint16_t data_address = resolve_tile_data_address(tile_index);
    // The decoding process converts the 8x8 data into 64 color palettes indexed from 0 to 3.
    decode_tile(data_address, out_pixels);
}

void PPU::decode_tile(uint16_t address, uint8_t tile_pixels[8][8]) const noexcept {
    
    /*
        $3C $7E
        $42 $42
        $42 $42
        $42 $42
        $7E $5E
        $7E $0A
        $7C $56
        $38 $7C
    */

    for (size_t row = 0; row < 8; row++)
    {
        uint8_t low_byte  = read_vram(address + row * 2);
        uint8_t high_byte = read_vram(address + row * 2 + 1);

        for (size_t col = 0; col < 8; col++)
        {
            uint8_t bit_position = 7 - col;

            uint8_t low_bit = (low_byte >> bit_position) & 0x01;
            uint8_t high_bit = (high_byte >> bit_position) & 0x01;

            uint8_t color_id = (high_bit << 1) | low_bit;

            tile_pixels[row][col] = color_id;
        }
    }
}

uint16_t PPU::resolve_tile_data_address(uint8_t tile_index) const noexcept {
    bool is_lcdc_4_active = lcd_control & 0x10;

    /*
        !! OUR VRAM IS AN ARRAY OF SIZE 0x2000 (8192 bytes).
        !! BECAUSE OF THAT, WE MUST SUBTRACT 0x8000 FROM THE REAL GAME BOY ADDRESS
        !! BEFORE USING IT AS AN INDEX. THIS FUNCTION MUST RETURN THE SUBTRACTED
        !! (OFFSET) VALUE, NOT THE RAW GAME BOY ADDRESS.
    */

    if (is_lcdc_4_active)
    {
        /* 
            BG & Window tile data area: 0 = 8800–97FF; 1 = 8000–8FFF

            Unsgined address
            In vram, tile data's are stored as 2 bytes long.
            Adres:     0x8000 - 0x800F   ->  tile_index 0
            Adres:     0x8010 - 0x801F   ->  tile_index 1
            Adres:     0x8020 - 0x802F   ->  tile_index 2
            Adres:     0x8030 - 0x803F   ->  tile_index 3
            ...
        */
        return (0x8000 + tile_index * 16) - 0x8000;
    }

    // Signed address
    // Pointer address is started 0x9000 because address is signed
    // It may be negative and address can point 0x8800 minimum. 
    int8_t signed_index = static_cast<int8_t>(tile_index);
    return( 0x9000 + signed_index * 16) - 0x8000;
}

uint16_t PPU::resolve_tile_map_address(bool is_window, int row, int col) const noexcept {
    /*
        Window tile map area : 0 = 9800–9BFF; 1 = 9C00–9FFF
        BG tile map area     : 0 = 9800–9BFF; 1 = 9C00–9FFF

        !! OUR VRAM IS AN ARRAY OF SIZE 0x2000 (8192 bytes).
        !! BECAUSE OF THAT, WE MUST SUBTRACT 0x8000 FROM THE REAL GAME BOY ADDRESS
        !! BEFORE USING IT AS AN INDEX. THIS FUNCTION MUST RETURN THE SUBTRACTED
        !! (OFFSET) VALUE, NOT THE RAW GAME BOY ADDRESS.
    */
    uint8_t bit_mask  = is_window ? 0x40 : 0x08;
    bool is_second_map = lcd_control & bit_mask;
    
    uint16_t map_start_address = is_second_map ? 0x9C00 : 0x9800;

    return (map_start_address + row * 32 + col) - 0x8000;
}

uint16_t PPU::resolve_cycle_count_by_mode() const noexcept {

    /*
        On the Game Boy, drawing each line takes a total of 456 cycles, and this process goes through three stages in sequence:
        
        OAM Scan        (80 Cycles)         : The stage of locating and preparing the characters/objects (sprites) to be drawn on the line.
        Drawing Pixels  (172-289 cycles)    : The stage of rendering (drawing) the prepared pixels onto the screen.
        H-Blank         (84-204 cycles)     : A brief pause after the current line has been drawn, before moving on to the next line.
        
        
        V-Blank 
    */
    switch (ppu_mode)
    {
        case Modes::horizontal_blank: return 204;
        case Modes::vertical_blank:   return 456;
        case Modes::oam_scan:         return 80;
        case Modes::drawing_pixels:   return 172;
        default:                      return 0;
    }
}

void PPU::set_ppu_mode(Modes mode) noexcept {

    // Bits 0-1 - Mode Flag (Mode 0-3) (Read Only)
    ppu_mode = mode;
    lcd_status = (lcd_status & 0xFC) | static_cast<uint8_t>(mode);

    // When the PPU enters a new mode, the interrupt alarms for that mode are triggered !!
    switch (ppu_mode)
    {
        case Modes::vertical_blank:
            // This mode is entered once all lines on the screen have been drawn. 
            // I use `set_frame_ready(true)` to notify the UI (I chose SDL2) that the screen has been fully drawn and is ready to be displayed.
            set_frame_ready(true);
            window_line = 0;
            interrupt_controller.request_interrupt(InterruptTypes::v_blank);
            
            /*
                From Pandocs
                -> Bit 4 - Mode 1 V-Blank STAT Interrupt source (1=Enable)
            */
            if (lcd_status & 0x10) {
                interrupt_controller.request_interrupt(InterruptTypes::lcd);
            }
            break;
        case Modes::horizontal_blank: 
            if (lcd_status & 0x08) {
                interrupt_controller.request_interrupt(InterruptTypes::lcd);
            }

            break;
        case Modes::oam_scan:         
            if (lcd_status & 0x20) {
                interrupt_controller.request_interrupt(InterruptTypes::lcd);
            }            
            
            break;
        default: break;
    }
}

void PPU::coincidence_check() noexcept {
    /*
        From Pandocs
        -> The gameboy permanently compares the value of the LYC and LY registers. When both values are identical, the coincident bit in the STAT register becomes set...

        From Wiki
        -> This bit [coincidence flag] is updated by the PPU whenever a new scanline is started or the contents of the LYC register change.
        -> One very popular reason is to indicate to the user when the video hardware is about to redraw a given LCD line. 
           This can be useful for dynamically controlling the SCX/SCY registers to perform special video effects.
    */
    if (ly == lyc)
    {
        lcd_status |= 0x04;
        
        /*
            From Pandocs
            -> Bit 6 - LYC=LY STAT Interrupt source (1=Enable) (Read/Write)
        */
        if (lcd_status & 0x40) {
            interrupt_controller.request_interrupt(InterruptTypes::lcd);
        }
        
        return;
    }

    lcd_status &= ~0x04;
}

bool PPU::is_ready_to_render() const noexcept {
    return is_frame_ready;
}

void PPU::set_frame_ready(bool ready) noexcept {
    is_frame_ready = ready;
}


bool PPU::is_bg_window_enabled() const noexcept {
    return lcd_control & 0x01;
}

bool PPU::is_obj_enabled() const noexcept {
    return lcd_control & 0x02;
}

bool PPU::is_tall_sprites_enabled() const noexcept {
    return lcd_control & 0x04;
}

bool PPU::is_window_enabled() const noexcept {
    return lcd_control & 0x20;
}

bool PPU::is_lcd_enabled() const noexcept {
    return lcd_control & 0x80;
}

void PPU::update_lcd_enabled(bool will_be_enabled) noexcept {
    /*
        From Pandocs 
        -> When the LCD is disabled, LY is forcibly set to 0, and since it’s read-only, the value never changes.
        -> Bits 0-2 return '0' when the LCD is off.

        From Wiki
        -> reset STAT.2 bit because if LY resets to 0, then never should be checked LY==LYC state.
        -> Reset PPU internal cycle counter (cycle_count = 0) so that when the LCD is turned back on, 
           scanline 0 starts exactly from the beginning (dot 0) of Mode 2, avoiding any timing misalignment in the first frame
    */
    if (is_lcd_enabled() && !will_be_enabled)
    {
        ly = 0;
        cycle_count = 0;
        set_ppu_mode(Modes::horizontal_blank);
        lcd_status = (lcd_status & 0xFB);
    }
}

uint8_t PPU::find_visible_sprites(uint8_t screen_y, Sprite out_sprites[10]) const noexcept {
    uint8_t sprite_size = is_tall_sprites_enabled() ? 16 : 8;
    uint8_t count = 0;

    for (size_t i = 0; i < 40 && count < 10; i++) {
        uint8_t sprite_y = read_oam(i * 4 + 0);
        int original_sprite_y = static_cast<int>(sprite_y) - 16;

        if (screen_y >= original_sprite_y && screen_y < (original_sprite_y + sprite_size)) {
            out_sprites[count] = Sprite{
                read_oam(i * 4 + 0),
                read_oam(i * 4 + 1),
                read_oam(i * 4 + 2),
                read_oam(i * 4 + 3),
                static_cast<uint8_t>(i)
            };
            count++;
        }
    }

    return count;
}

void PPU::sort_sprites_by_priority(Sprite sprites[10], uint8_t count) const noexcept {
    for (int a = 0; a < count - 1; a++) {
        for (int b = 0; b < count - 1 - a; b++) {
            bool should_swap = (sprites[b].x < sprites[b + 1].x) ||
                                (sprites[b].x == sprites[b + 1].x && sprites[b].oam_index < sprites[b + 1].oam_index);
            if (should_swap) {
                Sprite temp = sprites[b];
                sprites[b] = sprites[b + 1];
                sprites[b + 1] = temp;
            }
        }
    }
}

void PPU::draw_sprite(const Sprite& s, uint8_t screen_y) noexcept {
    uint8_t sprite_size = is_tall_sprites_enabled() ? 16 : 8;

    int real_y = static_cast<int>(s.y) - 16;
    int real_x = static_cast<int>(s.x) - 8;

    bool y_flip      = s.attributes & 0x40;
    bool x_flip      = s.attributes & 0x20;
    bool bg_priority = s.attributes & 0x80;
    bool palette_select = s.attributes & 0x10;

    uint8_t sprite_palette = palette_select ? obp1 : obp0;

    uint8_t tile_index = s.tile_index;
    if (sprite_size == 16) {
        tile_index &= 0xFE;
    }

    int row_in_sprite = screen_y - real_y;
    if (y_flip) {
        row_in_sprite = sprite_size - 1 - row_in_sprite;
    }

    uint8_t tile_offset = row_in_sprite / 8;
    uint8_t row_in_tile = row_in_sprite % 8;

    uint16_t tile_address = (0x8000 + (tile_index + tile_offset) * 16) - 0x8000;

    uint8_t pixels[8][8];
    decode_tile(tile_address, pixels);

    for (int x = 0; x < 8; x++) {
        int col_in_tile = x_flip ? (7 - x) : x;
        uint8_t color_id = pixels[row_in_tile][col_in_tile];

        if (color_id == 0) {
            continue;
        }

        int target_x = real_x + x;
        if (target_x < 0 || target_x >= static_cast<int>(RESOLUTION_WIDTH)) {
            continue;
        }

        if (bg_priority) {
            uint8_t existing = framebuffer[screen_y * RESOLUTION_WIDTH + target_x];
            if (existing != 0) {
                continue;
            }
        }

        framebuffer[screen_y * RESOLUTION_WIDTH + target_x] = apply_palette(color_id, sprite_palette);
    }
}

uint8_t PPU::apply_palette(uint8_t color_id, uint8_t palette) const noexcept {
    return (palette >> (color_id * 2)) & 0x03;
}