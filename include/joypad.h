#ifndef JOYPAD_H
#define JOYPAD_H

#include <stdint.h>

enum class Key : uint8_t {
    a,
    b,
    start,
    select,
    up,
    down,
    left,
    right
};

class InterruptController;

class Joypad {
public:
    explicit Joypad(InterruptController &interrupt_controller) noexcept;

    [[nodiscard]] uint8_t read() const noexcept;
    void write(uint8_t value) noexcept;

    void press_key(Key key) noexcept;
    void release_key(Key key) noexcept;

private:
    [[nodiscard]] uint8_t compute_lower_nibble() const noexcept; 

    InterruptController &interrupt_controller;

    uint8_t joyp;

    bool button_a;
    bool button_b;
    bool button_start;
    bool button_select;
    bool dpad_up;
    bool dpad_down;
    bool dpad_left;
    bool dpad_right;
};

#endif