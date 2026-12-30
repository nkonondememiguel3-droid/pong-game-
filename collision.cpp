#include "collision.h"

#include <cmath>

#include "ball.h"
#include "paddle.h"
#include "vector2d.h"

Collision::Collision(Paddle& paddle, Ball& ball) : paddle_(paddle), ball_(ball) {}

bool Collision::collide() {
    /*we are checking for collision between the game ball and one of the game
      paddle. Right now the ball is kinda of a square but we are going to treat
      it as a typical circle.*/

    Vector2& paddlePosition = paddle_.getPaddlePosition();
    float ballCenterX = ball_.getCenterX();
    float ballCenterY = ball_.getCenterY();
    Vector2& ballDimensions = ball_.getSize();
    Vector2& paddleDimensions = paddle_.getPaddleSize();

    /* first step is figure out which edge is the circle closest to */
    float closeX = ballCenterX;
    float closeY = ballCenterY;

    if (ballCenterX > paddlePosition.x + paddleDimensions.x)  // close to the right side
        closeX = paddlePosition.x + paddleDimensions.x;
    if (ballCenterX < paddlePosition.x)  // it's close to the left side.
        closeX = paddlePosition.x;

    if (ballCenterY > paddlePosition.y + paddleDimensions.y)  // close to the down side
        closeY = paddlePosition.y + paddleDimensions.y;
    if (ballCenterY < paddlePosition.y)  // close to the top side
        closeY = paddlePosition.y;

    /* second step is to calculate the distance between the paddle and the
       circle */
    float distX = closeX - ballCenterX;
    float distY = closeY - ballCenterY;
    float distance = std::sqrtf((distX * distX) + (distY * distY));

    /* final step, check for collision between the distance and the ball */
    if (distance <= ballDimensions.y)  // ballDimensions.y being the ball radius
        return true;

    return false;
}

