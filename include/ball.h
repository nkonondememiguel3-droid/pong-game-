#ifndef BALL_H
#define BALL_H

#include <SDL3/SDL_render.h>

#include "movable.h"
#include "vector2d.h"

struct Ball {
   public:
    Ball(SDL_Texture* texture, const Vector2& position);

    void update(float delta, float boundaryWidth, float boundaryHeight);
    void draw(SDL_Renderer* renderer) const;

    float getCenterY() const { return movable_.getCenterY(); }
    float getCenterX() const { return movable_.getCenterX(); }
    Vector2& getSize() { return movable_.size_; }

   private:
    Movable movable_;
    static constexpr float size_ = 32.0f;
};

#endif  // BALL_H

