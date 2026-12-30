#include "collision.h"

#include <cmath>

#include "ball.h"
#include "paddle.h"
#include "vector2d.h"

bool collide(const Paddle& paddle, const Ball& ball) {
    /*we are checking for collision between the game ball and one of the game
      paddle. Right now the ball is kinda of a square but we are going to treat
      it as a typical circle.*/

    const Vector2& paddlePosition = paddle.getPaddlePosition();
    const Vector2& paddleDimensions = paddle.getPaddleSize();
    float ballCenterX = ball.getCenterX();
    float ballCenterY = ball.getCenterY();
    float ballRadius = ball.getSize().y / 2.0f;  // the size is the diameter.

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
    float distance = std::sqrt((distX * distX) + (distY * distY));

    /* final step, the ball touches the paddle when the distance is not bigger
       than its radius */
    if (distance <= ballRadius) return true;

    return false;
}

