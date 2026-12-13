#include "audio.h"

/// @brief costruttore di default
chip8_audio::chip8_audio() {

    // specifiche audio
    const SDL_AudioSpec spec = {
        SDL_AUDIO_S16LE,
        1,
        AUDIO_FREQ
    };
    
    stream = SDL_OpenAudioDeviceStream(
        SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
        &spec,
        callback,
        this
    );

    // faccio ripartire l'audio dato che parte gia' spento
    SDL_ResumeAudioStreamDevice(stream);

    flag = false;
    idx_cicle = 0;
}


/// @brief distruttore
chip8_audio::~chip8_audio() {
    SDL_DestroyAudioStream(stream);
}


/// @brief callback per SDL
/// @param userdata 
/// @param stream 
/// @param additional_amount 
/// @param total_amount 
/// @return
void SDLCALL chip8_audio::callback(void *userdata, SDL_AudioStream *stream, int additional_amount, int total_amount) {
    auto* cast = static_cast<chip8_audio*>(userdata);
    Sint16 samples[additional_amount * 16];

    for (int i = 0; i < additional_amount * 16; ++i) {
        for (int b = cast->idx_cicle; b < 100; ++b) {
            if (cast->flag == 0) {
                samples[i] = 0;
            } 
            
            if (b >= 50 && b <= 99) {
                cast->flag = 0; 
            } else if (b >=0 && b < 50) {
                cast->flag = 1;
            } else {
                b = 0;
            }
            cast->idx_cicle = b;
        }
    }

}