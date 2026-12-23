#include "window.h"

#include <SDL3/SDL_init.h>

#include <cstdio>
#include <format>
#include <stdexcept>

GameWindow::GameWindow(const int& windowWidth, const int& windowHeight) {
  if (SDL_Init(SDL_INIT_VIDEO) == false) {
    fprintf(stderr, "failed to initialize the sdl library. error: %s\n", SDL_GetError());
    throw std::runtime_error(
        std::format("failed to initialize the sdl library. error: {}\n", SDL_GetError()));
  }

  if (SDL_CreateWindowAndRenderer("PongGame", windowWidth, windowHeight, SDL_WINDOW_RESIZABLE,
                                  &window, &renderer) == false) {
    fprintf(stderr, "failed to create window/renderer. error: %s\n", SDL_GetError());
    throw std::runtime_error(
        std::format("failed to create window/renderer. error: {}\n", SDL_GetError()));
  }
}

GameWindow::~GameWindow() {
  SDL_DestroyWindow(window);
  SDL_DestroyRenderer(renderer);
  SDL_Quit();
}

