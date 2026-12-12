#include "timer.h"

/// @brief decrementa i timer
void decrease(chip8_timer& timer) {
    --timer.delay;
    --timer.sound;
}