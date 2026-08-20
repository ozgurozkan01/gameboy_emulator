#ifndef GAMEBOY_H
#define GAMEBOY_H

#include "../3rdParty/SDL2/include/SDL2/SDL.h"

#include "../include/io.h"
#include "../include/cpu.h"
#include "../include/mmu.h"
#include "../include/ppu.h"
#include "../include/timer.h"
#include "../include/joypad.h"
#include "../include/cartridge.h"
#include "../include/interrupt_controller.h"

#include "../debugger/debugger.h"
#include "../debugger/disassembler.h"

#include <iostream>
#include <stdint.h>
#include <optional>
#include <bitset>

#define DEBUGGER_MODE false

namespace GBColors {
    inline constexpr SDL_Color WHITE      = {255, 255, 255, 255};
    inline constexpr SDL_Color LIGHT_GRAY = {170, 170, 170, 255};
    inline constexpr SDL_Color DARK_GRAY  = {85, 85, 85, 255};
    inline constexpr SDL_Color BLACK      = {0, 0, 0, 255};

    inline constexpr SDL_Color PALETTE[4] = { WHITE, LIGHT_GRAY, DARK_GRAY, BLACK };
}

class Gameboy {
public:
    explicit Gameboy(const std::string& rom_path) noexcept;

    void run() noexcept;

    void init_screen() noexcept;
private:
    void poll_event() noexcept;
    void render_frame() noexcept;

    const uint16_t WINDOW_HEIGHT; 
    const uint16_t WINDOW_WIDTH;

    SDL_Window   * window;
    SDL_Renderer * renderer;
    SDL_Texture  * texture;

    bool is_running;

    Cartridge cartridge;
    PPU ppu;
    Timer timer;
    InterruptController interrupt_controller;
    Joypad joypad;
    IO io;
    MMU mmu;
    CPU cpu;
    Disassembler disassembler;
    Debugger debugger;
};

#endif