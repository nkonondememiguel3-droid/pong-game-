#include "ball.h"

#include <SDL3/SDL_render.h>

#include "vector2d.h"

Ball::Ball(SDL_Texture* texture, const Vector2& position)
    : position_(position), velocity_(Vector2(250.0f, 250.0f)), ballTexture_(texture) {}

void Ball::update(float delta, float boundaryWidth, float boundaryHeight) {
    position_ += velocity_ * delta;

    if ((position_.x <= 0.0f && velocity_.x < 0.0f) ||
        (position_.x + size_ >= boundaryWidth && velocity_.x > 0.0f))
        velocity_.x = -velocity_.x;

    if ((position_.y <= 0.0f && velocity_.y < 0.0f) ||
        (position_.y + size_ >= boundaryHeight && velocity_.y > 0.0f))
        velocity_.y = -velocity_.y;
}

void Ball::draw(SDL_Renderer* renderer) const {
    SDL_FRect rectPos{.x = position_.x, .y = position_.y, .w = 32.0f, .h = 32.0f};
    SDL_RenderTexture(renderer, ballTexture_, nullptr, &rectPos);
}

