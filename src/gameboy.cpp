#include "../include/gameboy.h"

#include <chrono>
#include <thread>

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

    window   = SDL_CreateWindow(cartridge.get_title().c_str(), SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    texture  = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, ppu.RESOLUTION_WIDTH, ppu.RESOLUTION_HEIGHT);
}

void Gameboy::run() noexcept {
    using clock = std::chrono::steady_clock;
    constexpr uint32_t CYCLES_PER_FRAME = 70224; 
    const auto frame_duration = std::chrono::nanoseconds(16742706);

    auto fps_timer  = clock::now();
    auto next_frame = clock::now();
    int frame_count = 0;

    while (is_running) {
        poll_event();

        const uint64_t frame_start_dots = ppu.dot_counter;
        ppu.set_frame_ready(false);

        while (is_running &&
               !ppu.is_ready_to_render() &&
               (ppu.dot_counter - frame_start_dots) < CYCLES_PER_FRAME)
        {
            cpu.execute_instructions();
        }

        if (ppu.is_ready_to_render()) {
            render_frame();
            ppu.set_frame_ready(false);
            frame_count++;
        }

        next_frame += frame_duration;
        auto now = clock::now();
        if (next_frame > now) {
            std::this_thread::sleep_until(next_frame);
        } else if (now - next_frame > std::chrono::milliseconds(100)) {
            next_frame = now;
        }

        if (clock::now() - fps_timer >= std::chrono::seconds(1)) {
            std::cout << "[FPS] " << frame_count << "\n";
            frame_count = 0;
            fps_timer = clock::now();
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
    static uint32_t pixels[ppu.RESOLUTION_WIDTH * ppu.RESOLUTION_HEIGHT];

    for (size_t row = 0; row < ppu.RESOLUTION_HEIGHT; row++) {
        for (size_t col = 0; col < ppu.RESOLUTION_WIDTH; col++) {
            uint8_t color_index = ppu.read_framebuffer(row, col);
            SDL_Color c = GBColors::PALETTE[color_index];
            pixels[row * ppu.RESOLUTION_WIDTH + col] = (c.a << 24) | (c.r << 16) | (c.g << 8) | c.b;
        }
    }

    SDL_UpdateTexture(texture, nullptr, pixels, ppu.RESOLUTION_WIDTH * sizeof(uint32_t));
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(renderer);
}
