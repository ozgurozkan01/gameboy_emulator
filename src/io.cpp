#include "../include/io.h"
#include "../include/timer.h"
#include "../include/joypad.h"
#include "../include/interrupt_controller.h"

IO::IO(InterruptController &interrupt_controller, Joypad &joypad, Timer &timer) noexcept :
    timer(timer),
    joypad(joypad),
    interrupt_controller(interrupt_controller)
{}

uint8_t IO::read(uint16_t address) const noexcept {
    if (address == 0xFF00) {
        return joypad.read();
    }

    else if (address == 0xFF01) {
        return serial_transfer_data;
    }

    else if (address == 0xFF02) {
        return serial_transfer_control;
    }

    else if (address >= 0xFF04 && address <= 0xFF07) {
        return timer.read(address);
    }
    
    else if (address == 0xFF0F) {
        return interrupt_controller.read_if();
    }
    
    else if (address >= 0xFF10 && address <= 0xFF26) {
        // Audio
        return 0xff;
    }

    else if (address >= 0xFF30 && address <= 0xFF3F) {
        // Wave Pattern
        return 0xff;
    }

    else if (address == 0xFF46) {
        // OAM DMA Transfer
        return 0xff;
    }

    else if (address >= 0xFF40 && address <= 0xFF4B) {
        // LCD Control, Status, Position, Scrolling, and Palettes
        return 0xff;
    }
    
    return 0xff;
}

void IO::write(uint16_t address, uint8_t value) noexcept {
    if (address == 0xFF00) {
        joypad.write(value);
        std::cout << "Joypad Write Ran\n"; 
    }

    else if (address == 0xFF01) {
        serial_transfer_data = value;
    }

    else if (address == 0xFF02) {
        serial_transfer_control = value;

        bool is_transfer_enabled = serial_transfer_control & 0x80;
        bool is_master = serial_transfer_control & 0x01;

        if (is_master && is_transfer_enabled)
        {
            char c = serial_transfer_data;
            std::cout << c;
            std::cout.flush();

            serial_transfer_control &= ~0x80;
        }
    }

    else if (address >= 0xFF04 && address <= 0xFF07) {
        return timer.write(address, value);
    }
    
    else if (address == 0xFF0F) {
        return interrupt_controller.write_if(value);
    }
    
    else if (address >= 0xFF10 && address <= 0xFF26) {
        // Audio
    }

    else if (address >= 0xFF30 && address <= 0xFF3F) {
        // Wave Pattern
    }

    else if (address == 0xFF46) {
        // OAM DMA Transfer
    }

    else if (address >= 0xFF40 && address <= 0xFF4B) {
        // LCD Control, Status, Position, Scrolling, and Palettes
    }
}

    