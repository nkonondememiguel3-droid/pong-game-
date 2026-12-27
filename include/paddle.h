#ifndef PADDLE_H
#define PADDLE_H

#include <SDL3/SDL_render.h>
#include "movable.h"
#include "vector2d.h"

class Paddle {
   public:
    Paddle(SDL_Texture* texture, const Vector2& position, bool isComputer = false);

    void update(float delta, Vector2& boundaries);
    void draw() const;

   private:
    Movable movable_;
    bool isComputer_;
};

#endif  // PADDLE_H

