/**
 * CHIP-8 Emulator
 */

#include <iostream>
#include <fstream>
#include "inc/chip8.h"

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

    chip8* cchip8 = new chip8();
    // caricamento in memoria del programma o ROM
    cchip8->load(file);

    try {

        cchip8->decode(0x6A05);

        auto f1 = cchip8->fetch(); // 0x200
        cchip8->decode(f1);

        auto f2 = cchip8->fetch(); // 0x202
        cchip8->decode(f2);

        auto f3 = cchip8->fetch(); // 0x204
        cchip8->decode(f3);
    } catch (invalid_argument e) {
        cerr << e.what() << endl;
    }

    return 0;
}