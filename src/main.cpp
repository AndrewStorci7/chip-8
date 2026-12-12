/**
 * CHIP-8 Emulator
 */

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <stdexcept>
#include "chip8.h"
#include "config.h"

using namespace std;

int main(int argc, char* argv[])
{   
    try {
        int plat = chip8_config::pars_args(argc, argv);
    
        // apro il file in sola lettura e in modalita' binaria
        // la modalita' binaria dice al compilatore di non fare
        // conversioni del testo
        ifstream file(argv[1], ios::binary | ios::in);

        if (!file.is_open()) {
            cerr << "Error while opening the file" << endl;
            exit(1);
        }

        chip8* cchip8 = new chip8(plat);

        // caricamento in memoria del programma o ROM
        cchip8->load_data(file);

        try {
            cchip8->start();
        } catch (invalid_argument e) {
            cerr << e.what() << endl;
        }
    
    } catch (std::invalid_argument e) {
        cerr << e.what() << endl;
    }

    return 0;
}