#ifndef BALL_H
#define BALL_H

#include <SDL3/SDL_render.h>

struct Ball {
   public:
    Ball(SDL_Texture* texture);

    Ball(const SDL_Texture&) = delete;
    Ball& operator=(const SDL_Texture&) = delete;

   private:
    float x_, y_;
    float vx_, vy_;

    SDL_Texture* ballTexture_;
};

#endif /* BALL_H */

