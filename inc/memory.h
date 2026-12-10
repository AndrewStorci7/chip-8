/**
 * Header della memoria a 4kb:
 * Indirizzi da 0x000 a 0xFFF; I programmi si
 * caricano dall'indirzzo 0x200
 */

#pragma once

#include <fstream>
#include <cstdint>
#include "stack.h"
#include "register.h"

#define MEM_SIZE 4096 // 4 KB

using namespace std;

class chip8_memory
{
private:
    // memoria effettiva da 4KB
    uint8_t mem[MEM_SIZE];

public:
    chip8_memory();
};