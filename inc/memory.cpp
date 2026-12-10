#include "memory.h"
#include <iostream>

chip8_memory::chip8_memory()
{
    for (int i = 0; i < MEM_SIZE; ++i)
    {
        mem[i] = 0;
    }
}