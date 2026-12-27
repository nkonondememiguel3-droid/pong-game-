#include "paddle.h"

#include <SDL3/SDL_render.h>

#include <algorithm>

#include "vector2d.h"

Paddle::Paddle(SDL_Texture* texture, const Vector2& position, bool isComputer)
    : movable_{position, Vector2{0.0f, 0.0f}, Vector2{32.0f, 128.0f}, texture},
      isComputer_(isComputer) {}

void Paddle::update(float delta, int direction, float boundaries) {
    movable_.velocity_.y = direction * speed_;
    movable_.update(delta);
    // std::clamp(movable_.position_.y, 0.0f, boundaries - movable_.size_.y);
    movable_.position_.y =
        std::min(std::max(movable_.position_.y, 0.0f), boundaries - movable_.size_.y);
}

void Paddle::draw(SDL_Renderer* renderer) const { movable_.draw(renderer); }

