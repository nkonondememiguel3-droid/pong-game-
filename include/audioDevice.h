#ifndef AUDIO_DEVICE_H
#define AUDIO_DEVICE_H

#include <SDL3_mixer/SDL_mixer.h>

#include <format>
#include <stdexcept>
#include <string>

class AudioDevice {
   public:
    AudioDevice() {
        if (MIX_Init() == false) {
            throw std::runtime_error(std::format(
                "[AudioDevice]: failed to initialize the mixer library. \n\t\terror: ({})",
                SDL_GetError()));
        }

        mixer_ = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
        if (mixer_ == nullptr) {
            std::string errorMsg = SDL_GetError();
            MIX_Quit();
            throw std::runtime_error(std::format(
                "[AudioDevice]: failed to create the mixer. \n\t\terror: ({})", errorMsg));
        }
    }

    ~AudioDevice() {
        MIX_DestroyMixer(mixer_);
        MIX_Quit();
    }

    AudioDevice(const AudioDevice&) = delete;
    AudioDevice& operator=(const AudioDevice&) = delete;

    MIX_Mixer* getMixer() const { return this->mixer_; }

   private:
    MIX_Mixer* mixer_ = nullptr;
};

#endif  // AUDIO_DEVICE_H

