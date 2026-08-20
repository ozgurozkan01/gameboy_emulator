#include "../include/gameboy.h"

Gameboy::Gameboy(const std::string& rom_path) noexcept :
    timer(interrupt_controller),
    joypad(interrupt_controller), 
    ppu(interrupt_controller),
    io(interrupt_controller, joypad, timer, ppu), 
    mmu(interrupt_controller, cartridge, timer, ppu, io), 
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
        poll_event();
        
        if (ppu.is_ready_to_render())
        {
            render_frame();
            ppu.set_frame_ready(false);
        }
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Gameboy::poll_event() noexcept {
    SDL_Event event;
    
    while (SDL_PollEvent(&event)) {
        switch (event.type)
        {
            case SDL_QUIT: 
                is_running = false;  
                break;

            case SDL_KEYDOWN:
                switch (event.key.keysym.sym) {
                    case SDLK_z:      joypad.press_key(Key::a);      break;
                    case SDLK_x:      joypad.press_key(Key::b);      break;
                    case SDLK_RETURN: joypad.press_key(Key::start);  break;
                    case SDLK_RSHIFT: joypad.press_key(Key::select); break;
                    case SDLK_UP:     joypad.press_key(Key::up);     break;
                    case SDLK_DOWN:   joypad.press_key(Key::down);   break;
                    case SDLK_LEFT:   joypad.press_key(Key::left);   break;
                    case SDLK_RIGHT:  joypad.press_key(Key::right);  break;
                    default: break;
                }
                break;

            case SDL_KEYUP:
                switch (event.key.keysym.sym) {
                    case SDLK_z:      joypad.release_key(Key::a);      break;
                    case SDLK_x:      joypad.release_key(Key::b);      break;
                    case SDLK_RETURN: joypad.release_key(Key::start);  break;
                    case SDLK_RSHIFT: joypad.release_key(Key::select); break;
                    case SDLK_UP:     joypad.release_key(Key::up);     break;
                    case SDLK_DOWN:   joypad.release_key(Key::down);   break;
                    case SDLK_LEFT:   joypad.release_key(Key::left);   break;
                    case SDLK_RIGHT:  joypad.release_key(Key::right); break;
                    default: break;
                }
                break;

            default: break;
        }
    }
}

void Gameboy::render_frame() noexcept {
    const uint8_t SCALE = WINDOW_WIDTH / ppu.RESOLUTION_WIDTH;

    for (size_t row = 0; row < ppu.RESOLUTION_HEIGHT; row++)
    {
        for (size_t col = 0; col < ppu.RESOLUTION_WIDTH; col++)
        {
            uint8_t color_index = ppu.read_framebuffer(row, col);
            SDL_Color color = GBColors::PALETTE[color_index];
            
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

            SDL_Rect rect;
            rect.x = col * SCALE;
            rect.y = row * SCALE;
            rect.w = SCALE;
            rect.h = SCALE;

            SDL_RenderFillRect(renderer, &rect);
        }
    }

    SDL_RenderPresent(renderer);
}
