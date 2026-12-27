#include "game.h"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_process.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_timer.h>
#include <SDL3_mixer/SDL_mixer.h>

#include <algorithm>
#include <cstdint>

#include "paddle.h"
#include "resource.h"
#include "vector2d.h"
#include "window.h"

GameState::GameState(int windowWidth, int windowHeight)
    : gameWindow_{windowWidth, windowHeight},
      resource_(gameWindow_.getWindowRenderer(), audioDevice_.getMixer()),
      bgCourt_(resource_.getTexture("fancy-court.png")),
      bgSong_(resource_.getAudio("pong.mp3")),
      ball_(resource_.getTexture("fancy-ball.png"),
            Vector2{((float)windowWidth / 2) - 16.0f, ((float)windowHeight / 2) - 16.0f}),
      paddle01_(resource_.getTexture("fancy-paddle-blue.png"), Vector2{10.0f, 10.0f}),
      paddle02_(resource_.getTexture("fancy-paddle-green.png"), Vector2{758.0f, 200.0f}, true),
      isRunning_{true} {}

GameState::~GameState() {}

void GameState::playSong(MIX_Audio* audio) {
    musicTrack_.reset(MIX_CreateTrack(audioDevice_.getMixer()));
    if (musicTrack_ == nullptr || (MIX_SetTrackAudio(musicTrack_.get(), audio) == false)) {
        SDL_Log("[GameState::playSong]: music unavailable: \n\t\terror: %s\n", SDL_GetError());
        return;
    }

    MIX_SetTrackGain(musicTrack_.get(), 0.4f);

    SDL_PropertiesID options = SDL_CreateProperties();
    SDL_SetNumberProperty(options, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
    if (MIX_PlayTrack(musicTrack_.get(), options) == false)
        SDL_Log("[GameState::playSong]: can't play the music: \n\t\terror: %s", SDL_GetError());

    SDL_DestroyProperties(options);
}

void GameState::run() {
    uint64_t previous = SDL_GetTicks();

    playSong(bgSong_);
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

            case SDL_EVENT_WINDOW_RESIZED: {
                gameWindow_.setWindowWidth(event.window.data1);
                gameWindow_.setWindowHeight(event.window.data2);

                // update the game here too.
                // update(delta);

            } break;
        }
    }
}

void GameState::update(float delta) {
    int posWidth = gameWindow_.getWindowWidth();
    int posHeight = gameWindow_.getWindowHeight();

    delta = std::min(delta, 0.05f);

    const bool* keys = SDL_GetKeyboardState(nullptr);
    int direction = PADDLE_DIR_STILL;

    if (keys[SDL_SCANCODE_UP] == true) direction += PADDLE_DIR_UP;
    if (keys[SDL_SCANCODE_DOWN] == true) direction += PADDLE_DIR_DOWN;
    paddle01_.update(delta, direction, posHeight);

    int computerDirection = PADDLE_DIR_STILL;

    ball_.update(delta, posWidth, posHeight);
}

void GameState::render() {
    SDL_Renderer* renderer = gameWindow_.getWindowRenderer();

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    // load the court texture and draw it.
    SDL_RenderTexture(gameWindow_.getWindowRenderer(), bgCourt_, nullptr, nullptr);

    // render the ball texture.
    ball_.draw(gameWindow_.getWindowRenderer());
    // paddle01_.draw(gameWindow_.getWindowRenderer());
    paddle01_.draw(gameWindow_.getWindowRenderer());

    SDL_RenderPresent(renderer);
}

