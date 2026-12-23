#ifndef GAME_H
#define GAME_H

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
    bool isRunning_;

    void render();
    void handleEvents();
};

#endif  // GAME_H

