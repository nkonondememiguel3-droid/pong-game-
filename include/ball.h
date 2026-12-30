#ifndef BALL_H
#define BALL_H

#include <SDL3/SDL_render.h>

#include <cmath>

#include "movable.h"
#include "vector2d.h"

struct Ball {
   public:
    Ball(SDL_Texture* texture, const Vector2& position);

    void update(float delta, float boundaryWidth, float boundaryHeight);
    void draw(SDL_Renderer* renderer) const;

    float getCenterY() const { return movable_.getCenterY(); }
    float getCenterX() const { return movable_.getCenterX(); }
    const Vector2& getSize() const { return movable_.size_; }

    // set the direction instead of flipping it, so the ball can't get stuck in a paddle.
    void bounceRight() { movable_.velocity_.x = std::abs(movable_.velocity_.x); }
    void bounceLeft() { movable_.velocity_.x = -std::abs(movable_.velocity_.x); }

   private:
    Movable movable_;
    static constexpr float size_ = 32.0f;
};

#endif  // BALL_H

