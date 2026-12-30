#ifndef paddle_h
#define paddle_h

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
    Paddle(SDL_Texture* texture, const Vector2& position, const Vector2& paddleDimensins);

    void update(float delta, int direction, float boundaries);
    void draw(SDL_Renderer* renderer) const;

    float getCenterY() const;
    void setX(float x) { movable_.position_.x = x; }

    Vector2& getPaddlePosition() { return movable_.position_; }
    Vector2& getPaddleSize() { return movable_.position_; }

    static constexpr float speed_ = 300.0f;

   private:
    Movable movable_;
    bool isComputer_;
};

#endif  // PADDLE_H

