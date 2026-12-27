#ifndef MOVABLE_H
#define MOVABLE_H

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

#include "vector2d.h"

// a class that represent our object in the game.
// an object typically have:
//      a position
//      a velocity
// it can be:
//      drawn
//      updated
// class GameObject {
class Movable {
   public:
    Movable(SDL_Texture* objTexture, const Vector2& position, const Vector2& velocity)
        : position_(position), velocity_(velocity), objTexture_(objTexture) {}

    void draw(SDL_Renderer* renderer) const {
        SDL_FRect fRect{.x = position_.x, .y = position_.y, .w = 32.0f, .h = 32.0f};
        SDL_RenderTexture(renderer, objTexture_, nullptr, &fRect);
    }

    Vector2 getPosition() const { return this->position_; }
    void setPosition(Vector2& position) { position_ = position; }

    void setVolocity(Vector2& velocity) { velocity_ = velocity; }

    void update(float delta) { position_ += velocity_ * delta; }

   private:
    Vector2 position_;
    Vector2 velocity_;

    SDL_Texture* objTexture_;
};

#endif  // MOVABLE_H

