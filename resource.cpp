#include "resource.h"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>

#include <format>
#include <stdexcept>

Resource::Resource(SDL_Renderer* renderer, MIX_Mixer* mixer) : renderer_(renderer), mixer_(mixer) {
    const char* basePath = SDL_GetBasePath();
    if (basePath == nullptr)
        throw std::runtime_error(
            std::format("failed to get the path where the application was run from. error: {}",
                        SDL_GetError()));
    assetsPath_ = std::string{basePath} + "../assets/";
}

SDL_Texture* Resource::getTexture(const std::string& file) {
    std::unordered_map<std::string, std::unique_ptr<SDL_Texture, TextureDeleter>>::iterator it =
        textures_.find(file);
    if (it != textures_.end()) return it->second.get();  // if it is already find.

    std::string path = assetsPath_ + "images/" + file;
    std::unique_ptr<SDL_Texture, TextureDeleter> texture{IMG_LoadTexture(renderer_, path.c_str())};
    if (texture == nullptr)
        throw std::runtime_error(
            std::format("failed to load  the {} file. error: {}", file, SDL_GetError()));

    SDL_Texture* borrowed = texture.get();

    textures_[file] = std::move(texture);
    return borrowed;
}

MIX_Audio* Resource::getAudio(const std::string& file) {
    std::unordered_map<std::string, std::unique_ptr<MIX_Audio, AudioDeleter>>::iterator it =
        audios_.find(file);
    if (it != audios_.end()) return it->second.get();  // if it is already find.

    std::string path = assetsPath_ + "songs/" + file;
    std::unique_ptr<MIX_Audio, AudioDeleter> audio{MIX_LoadAudio(mixer_, path.c_str(), false)};
    if (audio == nullptr)
        throw std::runtime_error(
            std::format("failed to load {} file. error: {}\n", path, SDL_GetError()));

    MIX_Audio* borrowed = audio.get();

    audios_[file] = std::move(audio);
    return borrowed;
}

