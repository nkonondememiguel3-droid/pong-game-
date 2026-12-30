#ifndef collision_h
#define collision_h

#include "ball.h"
#include "paddle.h"

class Collision {
   public:
    Collision(Paddle& paddle, Ball& ball);

    bool collide();

   private:
    Paddle paddle_;
    Ball ball_;
};

#endif  // collision_h
