#include "timer.h"

/// @brief decrementa i timer
void decrease(chip8_timer& timer) {
    timer.delay = timer.delay > 0 ? --timer.delay : 0;
    timer.sound = timer.sound > 0 ? --timer.sound : 0;
}