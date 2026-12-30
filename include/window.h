#ifndef GAME_WINDOW_H
#define GAME_WINDOW_H

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>

#include <format>
#include <memory>
#include <stdexcept>

struct SdlContext {
   public:
    SdlContext() {
        // initialize the sdl3 library.
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) == false) {
            throw std::runtime_error(
                std::format("[SdlContext]: failed to initialize the sdl library.\n\t\terror: {}\n",
                            SDL_GetError()));
        }
    }
    ~SdlContext() { SDL_Quit(); }

    SdlContext(const SdlContext& sdlContext) = delete;
    SdlContext& operator=(const SdlContext& sdlContext) = delete;
};

struct WindowDeleter {
   public:
    void operator()(SDL_Window* window) const { SDL_DestroyWindow(window); }
};

struct RendererDeleter {
    void operator()(SDL_Renderer* renderer) const { SDL_DestroyRenderer(renderer); }
};

class GameWindow {
   public:
    GameWindow(const int& windowWidth, const int& windowHeight);

    GameWindow(const GameWindow&) = delete;
    GameWindow& operator=(const GameWindow&) = delete;

    float getWindowWidth() const { return this->windowWidth_; }
    void setWindowWidth(float windowWidth) { this->windowWidth_ = windowWidth; }

    float getWindowHeight() const { return this->windowHeight_; }
    void setWindowHeight(float windowHeight) { this->windowHeight_ = windowHeight; }

    SDL_Renderer* getWindowRenderer() const { return this->renderer_.get(); }
    SDL_Window* getWindowWindow() const { return this->window_.get(); }

   private:
    SdlContext sdlContext_;  // will initialize sdl3 and close it automatically when sdlContext_
                             // goes out of scope.

    std::unique_ptr<SDL_Window, WindowDeleter> window_;
    std::unique_ptr<SDL_Renderer, RendererDeleter> renderer_;

    float windowWidth_;
    float windowHeight_;
};

#endif  // GAME_WINDOW_H

