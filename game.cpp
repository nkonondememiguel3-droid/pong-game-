#include "game.h"

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_timer.h>

#include <cstdint>

#include "circle.h"
#include "window.h"

GameState::GameState(int windowWidth, int windowHeight)
    : gameWindow_{windowWidth, windowHeight}, isRunning_{true}, ball_(50) {}

GameState::~GameState() {}

void GameState::run() {
    uint64_t previous = SDL_GetTicks();

    while (isGameRunning()) {
        // compute the delta time.
        uint64_t now = SDL_GetTicks();
        float delta = (now - previous) / 1'000.0f;
        previous = now;

        // handle events;
        handleEvents();

        // update the state of the game;
        update(delta);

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
                stopGame();
                break;

            case SDL_EVENT_KEY_DOWN:
                if (event.key.key == SDLK_ESCAPE) stopGame();
                break;
        }
    }
}

void GameState::update(float delta) {
    // ...
}

void GameState::render() {
    SDL_Renderer* renderer = gameWindow_.getWindowRenderer();

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    ball_.drawCircle(renderer, 100, 100);

    SDL_RenderPresent(renderer);
}

