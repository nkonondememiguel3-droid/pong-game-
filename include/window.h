#ifndef GAME_WINDOW_H
#define GAME_WINDOW_H

#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>

class GameWindow {
   public:
    GameWindow(const int& windowWidth, const int& windowHeight);
    ~GameWindow();

    GameWindow(const GameWindow&) =
        delete;  // this prevent code like: GameWindow gameWindow2 { gameWindow1 };
    GameWindow& operator=(const GameWindow&) =
        delete;  // this prevent code like: GameWindow gameWindow2 = gameWindow1;

    int getWindowWidth() const { return this->windowWidth_; }
    void setWindowWidth(int windowWidth) { this->windowWidth_ = windowWidth; }

    int getWindowHeight() const { return this->windowHeight_; }
    void setWindowHeight(int windowHeight) { this->windowHeight_ = windowHeight; }

    SDL_Renderer* getWindowRenderer() const { return this->renderer_; }
    SDL_Window* getWindowWindow() const { return this->window_; }

   private:
    SDL_Window* window_;
    SDL_Renderer* renderer_;

    int windowWidth_;
    int windowHeight_;
};

#endif  // GAME_WINDOW_H
