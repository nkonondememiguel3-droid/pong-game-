#ifndef RESOURCE_H
#define RESOURCE_H

#include <SDL3/SDL_render.h>
#include <SDL3_mixer/SDL_mixer.h>

#include <memory>
#include <string>
#include <unordered_map>

struct TextureDeleter {
    void operator()(SDL_Texture* t) const { SDL_DestroyTexture(t); }
};

struct AudioDeleter {
    void operator()(MIX_Audio* audio) const { MIX_DestroyAudio(audio); }
};

class Resource {
   public:
    Resource(SDL_Renderer* renderer, MIX_Mixer* mixer);

    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;

    SDL_Texture* getTexture(const std::string& file);
    MIX_Audio* getAudio(const std::string& file);

   private:
    std::string assetsPath_;  // the base path where we sould look for the resources.

    SDL_Renderer* renderer_;
    MIX_Mixer* mixer_;

    std::unordered_map<std::string, std::unique_ptr<SDL_Texture, TextureDeleter>> textures_;
    std::unordered_map<std::string, std::unique_ptr<MIX_Audio, AudioDeleter>> audios_;
};

#endif  // RESOURCE_H

