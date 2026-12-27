#ifndef GAME_H
#define GAME_H

#include <SDL3_mixer/SDL_mixer.h>

#include <memory>

#include "audioDevice.h"
// #include "ball.h"
#include "movable.h"
#include "resource.h"
#include "window.h"

struct TrackDeleter {
   public:
    void operator()(MIX_Track* track) const { MIX_DestroyTrack(track); }
};

class GameState {
   public:
    GameState(int windowWidth, int windowHeight);
    ~GameState();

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
    Movable ball_;
    Movable paddle01_;
    Movable paddle02_;

    bool isRunning_;

    void playSong(MIX_Audio* audio);

    void handleEvents();
    void update(float delta);
    // bool collisionCheck();
    void render();
};

#endif  // GAME_H

