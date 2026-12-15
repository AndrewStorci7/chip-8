#include "register.h"
#include <iostream>

chip8_register::chip8_register() {

    // printf("chip8_register() constructor\n");

    pc = 0x200;
    regi = 0x000;
    
    for (int i = 0; i < REGISTER_SIZE; ++i) {
        V[i] = 0;
    }
}

// void chip8_register::setPC(const uint16_t new_pc) {
//     if (new_pc > 0xFFF || new_pc < 0x000) {
//         throw invalid_argument("PC overflow, maximum address is 0xFFF, minimum address is 0x000");
//     }

//     pc = new_pc;
// }

// uint16_t chip8_register::getPC() {
//     return pc;
// }