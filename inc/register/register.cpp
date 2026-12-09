#include "inc/register.h"

chip8_register* init_register() {
    chip8_register* reg;
    
    for (int i = 0; i < 16; ++i) {
        reg->V[i] = 0;
    }

    reg->pc = 0;
}