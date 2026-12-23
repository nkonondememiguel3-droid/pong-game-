#ifndef GAME_H
#define GAME_H

#include "window.h"

class GameState {
   public:
    GameState(const int& windowWidth, const int& windowHeight);
    ~GameState();

   private:
    GameWindow gameWindow;
    bool isRunning;
};

#endif  // GAME_H

