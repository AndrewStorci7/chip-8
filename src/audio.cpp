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
    int size = additional_amount / 2;
    int16_t* samples = new int16_t[size];

    for (int i = 0; i < size; ++i) {

        cast->idx_cicle = cast->idx_cicle >= size ? 0 : i; 

        if (cast->flag == 0) {
            samples[i] = 0;
        } else if (cast->idx_cicle >= size / 2) {
            samples[i] = VOLUME;
        } else {
            samples[i] = VOLUME;
        }

        cast->idx_cicle = cast->idx_cicle >= size ? 0 : i + 1; 
    }
    
    // invio il buffer all'uscita audio
    SDL_PutAudioStreamData(stream, samples, size);

    delete[] samples;

}