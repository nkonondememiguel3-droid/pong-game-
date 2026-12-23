#include "window.h"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>

#include <cstdio>
#include <format>
#include <stdexcept>
#include <string>

GameWindow::GameWindow(const int& windowWidth, const int& windowHeight) {
    // initialize the sdl3 library.
    if (SDL_Init(SDL_INIT_VIDEO) == false) {
        throw std::runtime_error(
            std::format("failed to initialize the sdl library. error: {}\n", SDL_GetError()));
    }

    // create the window and the renderer.
    if (SDL_CreateWindowAndRenderer("PongGame", windowWidth, windowHeight, SDL_WINDOW_RESIZABLE,
                                    &window_, &renderer_) == false) {
        // // TODO: if the window or renderer creation fail, an exception will be sent and the
        // deconstructor of the GameWindow class will not be call and that will resolte in memory
        // leak; We'll have to fix this later. //
        throw std::runtime_error(
            std::format("failed to create window/renderer. error: {}\n", SDL_GetError()));
    }
    if (SDL_SetRenderVSync(renderer_, 1) == false)
        throw std::runtime_error( std::format("failed to enable the vertical synchronization. error: {}", std::string{SDL_GetError()}));

    this->windowWidth_ = windowWidth;
    this->windowHeight_ = windowHeight;
}

GameWindow::~GameWindow() {
    SDL_DestroyRenderer(renderer_);
    SDL_DestroyWindow(window_);
    SDL_Quit();
}

