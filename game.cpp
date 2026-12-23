#include "game.h"

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_render.h>

#include "window.h"

GameState::GameState(int windowWidth, int windowHeight)
    : gameWindow_{windowWidth, windowHeight}, isRunning_{true} {}

void GameState::run() {
    while (isGameRunning()) {
        // handle events;
        handleEvents();

        // update the state of the game;

        // draw the new state of the game to the renderer;
        render();
    }
}

void GameState::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        // if (event.type == SDL_EVENT_QUIT) stopGame();
        switch (event.type) {
          case SDL_EVENT_QUIT:
            stopGame(); break;

          case SDL_EVENT_KEY_DOWN:
            if (event.key.key == SDLK_ESCAPE) stopGame() ;
            break;
        }
    }
}

void GameState::render() {
    SDL_Renderer* renderer = gameWindow_.getWindowRenderer();

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    SDL_RenderPresent(renderer);
}

