#include "../include/ppu.h"

PPU::PPU() noexcept : 
    lcd_control(0x91),
    total_cycle(0) 
{}

void PPU::tick(uint8_t cycle) noexcept {
    total_cycle += cycle;    
}

void PPU::write(uint16_t address, uint8_t value) noexcept {
    if (address == 0xFF40) { lcd_control = value; }
    if (address == 0xFF41) { }
    if (address == 0xFF42) { }
    if (address == 0xFF43) { }
    if (address == 0xFF44) { }
    if (address == 0xFF45) { }
    if (address == 0xFF46) { }
    if (address == 0xFF47) { }
    if (address == 0xFF48) { }
    if (address == 0xFF49) { }
    if (address == 0xFF4A) { }
    if (address == 0xFF4B) { }
}

uint8_t PPU::read(uint16_t address) const noexcept {
    if (address == 0xFF40) { return lcd_control; }
    if (address == 0xFF41) { return 0xFF; }
    if (address == 0xFF42) { return 0xFF; }
    if (address == 0xFF43) { return 0xFF; }
    if (address == 0xFF44) { return 0xFF; }
    if (address == 0xFF45) { return 0xFF; }
    if (address == 0xFF46) { return 0xFF; }
    if (address == 0xFF47) { return 0xFF; }
    if (address == 0xFF48) { return 0xFF; }
    if (address == 0xFF49) { return 0xFF; }
    if (address == 0xFF4A) { return 0xFF; }
    if (address == 0xFF4B) { return 0xFF; }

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