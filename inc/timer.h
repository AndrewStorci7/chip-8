/**
 * CHIP-8 - Timer
 * Timer che gestisce il frame rate
 * e il sound
 */

#pragma once

#include <cstdio>
#include <cstdint>

#define TICK uint64_t(1e9 / 60)

struct chip8_timer
{
    uint8_t sound;
    uint8_t delay;

    chip8_timer()
        : sound(0), delay(0) {
        // printf("chip8_stack() constructor\n");
    }; 
};

/// @brief decrementa i timer
void decrease(chip8_timer& timer);