#include "game.h"

#include "window.h"

GameState::GameState(const int& windowWidth, const int& windowHeight) {
  this->gameWindow = GameWindow(windowWidth, windowHeight);
  this->isRunning = true;
}

GameState::~GameState() {}

