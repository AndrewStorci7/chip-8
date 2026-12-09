/**
 * CHIP-8 Emulator
 */

#include <iostream>
#include "inc/memory.h"
#include <fstream>

using namespace std;

int main(int argc, char* argv[])
{
    if (argc < 2) {
        cerr << "Usage: chip.exe <FILE.ch8>" << endl;
        exit(1);
    }

    if (argv[1] == nullptr) {
        cerr << "File not valid" << endl;
        exit(1);
    }

    // apro il file in sola lettura e in modalita' binaria
    // la modalita' binaria dice al compilatore di non fare
    // conversioni del testo
    ifstream file(argv[1], ios::binary | ios::in);

    if (!file.is_open()) {
        cerr << "Error while opening the file" << endl;
        exit(1);
    }

    chip8_register* reg = new chip8_register();
    chip8_memory* mem = new chip8_memory();

    mem->load(file);
    mem->fetch(*reg); // 0x200

    mem->fetch(*reg); // 0x202

    mem->fetch(*reg); // 0x204

    // printf("0x%04X\n", (0x6A05 & 0x0F00) >> 8);

    // cout << "(0x000a == 0xa) ? " << ((0x000a == 0xa) ? "Si" : "No") << endl;

    return 0;
}