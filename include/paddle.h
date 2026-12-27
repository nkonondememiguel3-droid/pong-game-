#ifndef PADDLE_H
#define PADDLE_H

#include "vector2d.h"

class Paddle {
   public:
    Paddle();

   private:
    Vector2 position;
    Vector2 velocity;
};

#endif  // PADDLE_H

