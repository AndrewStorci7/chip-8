#include "audio.h"

/// @brief costruttore di default
chip8_audio::chip8_audio() {

    flag = false;
    idx_cicle = 0;

    // specifiche audio
    const SDL_AudioSpec spec = {
        SDL_AUDIO_S16LE,
        1,
        SAMPLE_RATE
    };
    
    stream = SDL_OpenAudioDeviceStream(
        SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
        &spec,
        callback,
        this
    );

    // faccio ripartire l'audio dato che parte gia' spento
    SDL_ResumeAudioStreamDevice(stream);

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
    int cicles = SAMPLE_RATE / AUDIO_FREQ;

    for (int i = 0; i < size; ++i) {
        if (cast->flag == 0) {
            samples[i] = 0;
        } else if (cast->idx_cicle >= cicles / 2) {
            // basso
            samples[i] = -VOLUME;
        } else {
            // alto
            samples[i] = VOLUME;
        }

        cast->idx_cicle = cast->idx_cicle >= cicles - 1 ? 0 : cast->idx_cicle + 1; 
    }
    
    // invio il buffer all'uscita audio
    SDL_PutAudioStreamData(stream, samples, size * 2);

    delete[] samples;

}