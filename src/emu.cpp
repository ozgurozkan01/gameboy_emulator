#include "../include/gameboy.h"

int main(int argc, char* argv[]) {

    if (argc < 2)
    {
        std::cerr << "You did not enter rom path correctly !" << std::endl;
        return -1;
    }
    
    std::string rom_path = argv[1];

    std::cout << rom_path << std::endl;
    
    Gameboy gameboy(rom_path);

    gameboy.run();

    return 0;
}