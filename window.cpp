#include "window.h"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>

#include <format>
#include <stdexcept>

GameWindow::GameWindow(const int& windowWidth, const int& windowHeight) {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    // create the window and the renderer.
    if (SDL_CreateWindowAndRenderer("PongGame", windowWidth, windowHeight, SDL_WINDOW_RESIZABLE,
                                    &window, &renderer) == false) {
        throw std::runtime_error(std::format(
            "[GameWindow::GameWindow]: failed to create window/renderer. \n\t\terror: {}\n",
            SDL_GetError()));
    }

    window_.reset(window);
    renderer_.reset(renderer);

    // SDL_SetRenderLogicalPresentation(renderer_.get(), 800, 600,
    // SDL_LOGICAL_PRESENTATION_STRETCH);
    if (SDL_SetRenderVSync(renderer_.get(), 1) == false)
        SDL_Log(
            "[GameWindow::GameWindow]: failed to enable the vertical synchronization. \n\t\terror: "
            "%s\n",
            SDL_GetError());

    this->windowWidth_ = windowWidth;
    this->windowHeight_ = windowHeight;
}

GameWindow::~GameWindow() {
    // window_.reset();
    // renderer_.reset();
}

