#include "paddle.h"

#include <SDL3/SDL_render.h>

#include "vector2d.h"

Paddle::Paddle(SDL_Texture* texture, const Vector2& position, bool isComputer)
    : movable_{position, Vector2{255.0f, 255.0f}, Vector2{100.0f, 100.0f}, texture},
      isComputer_(isComputer) {}

void Paddle::update(float delta, Vector2& boundaries) {
    movable_.update(delta);

    if (isComputer_) {

    } else {

    }

}

