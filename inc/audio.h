/**
 * CHIP-8 - gestione dell'audio
 */

#pragma once

#include <SDL3/SDL.h>
#include <atomic>

#define AUDIO_FREQ 441          // frequenza 
#define SAMPLE_RATE  44100      // sample rate
#define VOLUME ((1.0 / 10.0) * 32767.0) // volume 

class chip8_audio
{
private:
    /// @brief audio stream
    SDL_AudioStream* stream = nullptr;

public:

    /// @brief flag per suono "acceso"/"spento"
    std::atomic_bool flag; 
    
    /// @brief salvo la posizione nel ciclo
    /// per rendere il suono continuo e privo di scatti
    uint8_t idx_cicle;

    /// @brief costruttore di default
    chip8_audio();

    /// @brief distruttore
    ~chip8_audio();

    /// @brief construttore di copia disabilitato
    /// @param other 
    chip8_audio(const chip8_audio& other) = delete;
    
    /// @brief operatore di assegnamento disabilitato
    /// @param other 
    /// @return 
    chip8_audio& operator=(const chip8_audio& other) = delete;

    /// @brief callback per SDL
    /// @param userdata 
    /// @param stream 
    /// @param additional_amount 
    /// @param total_amount 
    /// @return 
    static void SDLCALL callback(void *userdata, SDL_AudioStream *stream, int additional_amount, int total_amount);

};