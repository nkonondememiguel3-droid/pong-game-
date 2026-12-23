#ifndef GAME_WINDOW_H
#define GAME_WINDOW_H

#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>

class GameWindow {
 public:
  GameWindow(const int& windowWidth, const int& windowHeight);
  ~GameWindow();

 private:
  SDL_Window* window;
  SDL_Renderer* renderer;
};

#endif  // GAME_WINDOW_H
