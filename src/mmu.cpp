#include "../include/mmu.h"
#include "../include/ppu.h"
#include "../include/io.h"
#include "../include/timer.h"
#include "../include/cartridge.h"
#include "../include/interrupt_controller.h"
#include <fstream>

MMU::MMU(InterruptController &interrupt_controller, Cartridge &cartridge, Timer &timer, PPU &ppu, IO &io) noexcept :
    io(io),
    ppu(ppu),
    timer(timer),
    cartridge(cartridge),
    interrupt_controller(interrupt_controller)
{}

void MMU::write(uint16_t address, uint8_t value) noexcept {
    timer.tick(4, *this);
    ppu.tick(4);

    if (address < 0x8000) {
        cartridge.write_rom(address, value);
        return;
    }
    
    if (address < 0xA000) {
        ppu.write_vram(address - 0x8000, value);
        return;
    }
    
    if (address < 0xC000) {
        cartridge.write_ram(address, value);
        return;
    }

    if (address < 0xE000) {
        wram[address - 0xC000] = value;
        return;
    }

    if (address < 0xFE00) {
        wram[address - 0xE000] = value;
        return;
    }

    if (address < 0xFEA0) {
        ppu.write_oam(address - 0xFE00, value);
        return;
    }

    if (address < 0xFF00) {
        // Not usable
        return;
    }

    if (address < 0xFF80) {
        io.write(address, value);
        return;
    }
    
    if (address < 0xFFFF) {
        hram[address - 0xFF80] = value;
        return;
    }
    
    if (address == 0xFFFF) {
        interrupt_controller.write_ie(value);
        return;
    }
}

uint8_t MMU::read(uint16_t address) noexcept {
    timer.tick(4, *this);
    ppu.tick(4);
    
    if (address < 0x8000) {
        return cartridge.read_rom(address);
    }
    
    if (address < 0xA000) {
        return ppu.read_vram(address - 0x8000);
    }
    
    if (address < 0xC000) {
        return cartridge.read_ram(address);
    }

    if (address < 0xE000) {
        return wram[address - 0xC000];
    }

    if (address < 0xFE00) {
        return wram[address - 0xE000];
    }

    if (address < 0xFEA0) {
        return  ppu.read_oam(address - 0xFE00);
    }

    if (address < 0xFF00) {
        // Not usable
        return 0xff;
    }

    if (address < 0xFF80) {
        return io.read(address);;
    }

    if (address < 0xFFFF) {
        return hram[address - 0xFF80];
    }

    if (address == 0xFFFF) {
        return interrupt_controller.read_ie();
    }

    return 0xff;
}