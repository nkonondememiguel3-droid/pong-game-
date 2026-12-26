#ifndef GAME_H
#define GAME_H

#include "audioDevice.h"
#include "resource.h"
#include "window.h"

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

    bool isRunning_;

    void handleEvents();
    void update(float delta);
    void render();
};

#endif  // GAME_H

