/**
 * CHIP-6 a 16 livelli
 */

#pragma once

#include <cstdint>

#define MAX_LEVEL 16

struct chip8_stack
{
    // stack 
    std::uint16_t stack[MAX_LEVEL];

    // ultima posizione occupata
    // SP - Stack Pointer
    int sp = 0;
};

void chip8_stack_push(const std::uint16_t adr);
