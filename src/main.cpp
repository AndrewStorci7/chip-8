/**
 * CHIP-8 Emulator
 */

#include <iostream>
#include <fstream>
#include "chip8.h"

using namespace std;

int main(int argc, char* argv[])
{

    chip8_monitor mon;
    auto b = mon[1][1];

    mon[1][1] = false;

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

    chip8* cchip8 = new chip8();
    // caricamento in memoria del programma o ROM
    cchip8->load(file);

    try {
        // auto tmp_pc = 0x000;
        // do {
        //     tmp_pc = cchip8->reg.pc;
        //     uint16_t instruction = cchip8->fetch();
        //     cchip8->decode(instruction);
        // } while (tmp_pc != cchip8->reg.pc);

        // cchip8->monitor.print();

        cchip8->start();
    } catch (invalid_argument e) {
        cerr << e.what() << endl;
    }

    return 0;
}