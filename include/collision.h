#ifndef COLLISION_H
#define COLLISION_H

#include "ball.h"
#include "paddle.h"

// returns true when the ball touches the paddle.
bool collide(const Paddle& paddle, const Ball& ball);

#endif  // COLLISION_H
