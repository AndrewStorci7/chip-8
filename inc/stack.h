/**
 * CHIP-6 a 16 livelli
 */

#pragma once

#include <cstdint>

#define MAX_LEVEL 16

using namespace std;

class chip8_stack
{
private:
    // stack
    uint16_t stack[MAX_LEVEL];

    // ultima posizione occupata
    // SP - Stack Pointer
    int sp = 0;

public:
    /// @brief push nello stack, avanza lo stack
    /// pointer
    /// @param adr
    void push(const uint16_t adr);

    /// @brief preleva l'ultimo elemento dello stack
    /// @return valore della stack
    uint16_t pop();
};