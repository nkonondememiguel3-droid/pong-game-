#ifndef MOVABLE_H
#define MOVABLE_H

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

#include "vector2d.h"

// a struct that represent our object in the game.
// an object typically have:
//      a position
//      a velocity
// it can be:
//      drawn
//      updated
// class GameObject {
struct Movable {
    Vector2 position_;
    Vector2 velocity_;
    Vector2 size_;
    SDL_Texture* objTexture_;

    void draw(SDL_Renderer* renderer) const {
        SDL_FRect fRect{position_.x, position_.y, size_.x, size_.y};
        SDL_RenderTexture(renderer, objTexture_, nullptr, &fRect);
    }

    float getCenterY() const { return position_.y + size_.y / 2.0f; }
    float getCenterX() const { return position_.x + size_.x / 2.0f; }

    void update(float delta) { position_ += velocity_ * delta; }
};

#endif  // MOVABLE_H

