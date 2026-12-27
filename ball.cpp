#include "ball.h"

#include <SDL3/SDL_render.h>

#include "vector2d.h"

Ball::Ball(SDL_Texture* texture, const Vector2& position)
    : movable_{position, Vector2{250.0f, 180.0f}, Vector2{size_, size_}, texture} {}

void Ball::update(float delta, float boundaryWidth, float boundaryHeight) {
    movable_.update(delta);

    Vector2& pos = movable_.position_;
    Vector2& vel = movable_.velocity_;

    if ((pos.x <= 0.0f && vel.x < 0.0f) || (pos.x + size_ >= boundaryWidth && vel.x > 0.0f))
        vel.x = -vel.x;
    if ((pos.y <= 0.0f && vel.y < 0.0f) || (pos.y + size_ >= boundaryHeight && vel.y > 0.0f))
        vel.y = -vel.y;
}

void Ball::draw(SDL_Renderer* renderer) const { movable_.draw(renderer); }

