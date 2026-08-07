#include "../include/gameboy.h"

Gameboy::Gameboy(const std::string& rom_path) noexcept : 
    joypad(interrupt_controller), 
    io(interrupt_controller, joypad, timer), 
    mmu(interrupt_controller, cartridge, timer, io), 
    cpu(mmu, ppu, interrupt_controller, timer), 
    disassembler(mmu), 
    debugger(cpu, mmu, timer, interrupt_controller, disassembler),

    is_running(true),
    WINDOW_HEIGHT(288),
    WINDOW_WIDTH(320)
{
    if (!cartridge.load_rom(rom_path)) {
        std::cerr << "ROM could NOT be loaded: " << rom_path << std::endl;
        std::exit(1);
    }
    init_screen();
}

void Gameboy::init_screen() noexcept {
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS);

    window = SDL_CreateWindow(cartridge.get_title().c_str(), SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

    if (window == nullptr) {}

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    if (renderer == nullptr) {}
}

void Gameboy::run() noexcept {
    while (is_running) {
    #if DEBUGGER_MODE
        debugger.print();
    #endif
        cpu.execute_instructions();

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type)
            {
                case SDL_QUIT: is_running = false;  break;
                case SDL_KEYDOWN: break;
                case SDL_KEYUP: break;
                default: break;
            }
        }
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
}
