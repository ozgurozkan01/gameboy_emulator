#include "../include/joypad.h"
#include "../include/interrupt_controller.h"

Joypad::Joypad(InterruptController &interrupt_controller) noexcept : 
    interrupt_controller(interrupt_controller),
    joyp{0xff},
    button_a       (false),
    button_b       (false),
    button_start   (false),
    button_select  (false),
    dpad_up        (false),
    dpad_down      (false),
    dpad_left      (false),
    dpad_right     (false)
{}

uint8_t Joypad::compute_lower_nibble() const noexcept {
    uint8_t lower_nibble = 0x0f;

    bool buttons_selected = (joyp & 0x10) == 0;
    bool dpad_selected    = (joyp & 0x20) == 0;

    if (buttons_selected) {
        if (button_a)      lower_nibble &= ~0x01;
        if (button_b)      lower_nibble &= ~0x02;
        if (button_select) lower_nibble &= ~0x04;
        if (button_start)  lower_nibble &= ~0x08;
    }

    if (dpad_selected) {
        if (dpad_right) lower_nibble &= ~0x01;
        if (dpad_left)  lower_nibble &= ~0x02;
        if (dpad_up)    lower_nibble &= ~0x04;
        if (dpad_down)  lower_nibble &= ~0x08;
    }

    return lower_nibble;
} 


uint8_t Joypad::read() const noexcept {
    uint8_t lower_nibble = compute_lower_nibble();
    return 0xC0 | (joyp & 0x30) | lower_nibble;
}

void Joypad::write(uint8_t value) noexcept {
    joyp = (joyp & 0xCF) | (value & 0x30);
}

void Joypad::press_key(Key key) noexcept {
    uint8_t before = compute_lower_nibble();
    
    switch (key)
    {
        case Key::a:        button_a        = true; break;
        case Key::b:        button_b        = true; break;
        case Key::start:    button_start    = true; break;
        case Key::select:   button_select   = true; break;
        case Key::up:       dpad_up         = true; break;
        case Key::down:     dpad_down       = true; break;
        case Key::left:     dpad_left       = true; break;
        case Key::right:    dpad_right      = true; break;
        default:                                    break;
    }

    uint8_t after = compute_lower_nibble();

    //                       1         0
    bool is_interrupt_triggered = (before & ~after) != 0; 
    if (is_interrupt_triggered)
    {
        interrupt_controller.request_interrupt(InterruptTypes::joypad);
    }
}

void Joypad::release_key(Key key) noexcept {
    switch (key)
    {
        case Key::a:        button_a        = false; break;
        case Key::b:        button_b        = false; break;
        case Key::start:    button_start    = false; break;
        case Key::select:   button_select   = false; break;
        case Key::up:       dpad_up         = false; break;
        case Key::down:     dpad_down       = false; break;
        case Key::left:     dpad_left       = false; break;
        case Key::right:    dpad_right      = false; break;
        default:                                     break;
    }
}