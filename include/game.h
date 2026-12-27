#ifndef GAME_H
#define GAME_H

#include <SDL3_mixer/SDL_mixer.h>

#include <memory>

#include "audioDevice.h"
#include "ball.h"
#include "paddle.h"
#include "resource.h"
#include "window.h"

struct TrackDeleter {
   public:
    void operator()(MIX_Track* track) const { MIX_DestroyTrack(track); }
};

class GameState {
   public:
    GameState(int windowWidth, int windowHeight);

    bool isGameRunning() const { return this->isRunning_; }
    void stopGame() { this->isRunning_ = false; }

    void run();

   private:
    GameWindow gameWindow_;
    AudioDevice audioDevice_;
    Resource resource_;

    SDL_Texture* bgCourt_;
    MIX_Audio* bgSong_;
    std::unique_ptr<MIX_Track, TrackDeleter> musicTrack_;

    // Ball ball_;
    Ball ball_;
    Paddle paddle01_;
    Paddle paddle02_;

    bool isRunning_;

    // the size of the game world: the height is fixed and the width follows the window's shape.
    static constexpr float gameHeight_ = 600.0f;
    float gameWidth_ = 800.0f;

    void playSong(MIX_Audio* audio);

    void updateGameSize();
    void handleEvents();
    void update(float delta);
    // bool collisionCheck();
    void render();
};

#endif  // GAME_H

