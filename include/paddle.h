#ifndef PADDLE_H
#define PADDLE_H

#include <SDL3/SDL_render.h>

#include "movable.h"
#include "vector2d.h"

enum PaddleDirection {
    PADDLE_DIR_UP = -1,
    PADDLE_DIR_DOWN = 1,
    PADDLE_DIR_STILL = 0,
};

class Paddle {
   public:
    Paddle(SDL_Texture* texture, const Vector2& position, const Vector2& paddleDimensions);

    void update(float delta, int direction, float boundaries);
    void draw(SDL_Renderer* renderer) const;

    float getCenterY() const;
    void setX(float x) { movable_.position_.x = x; }

    const Vector2& getPaddlePosition() const { return movable_.position_; }
    const Vector2& getPaddleSize() const { return movable_.size_; }

    static constexpr float speed_ = 300.0f;

   private:
    Movable movable_;
};

#endif  // PADDLE_H

