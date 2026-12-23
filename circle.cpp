#include "circle.h"

#include <SDL3/SDL_render.h>
#include <SDL3/SDL_stdinc.h>

Circle::Circle(float radius) : radius_{radius} {}

void Circle::drawCircle(SDL_Renderer* renderer, float cx, float cy) {
    for (int i = 0; i < circleSegments; i++) {
        float angle = ((float)i / (float)circleSegments) * SDL_PI_F * 2.0f;
        points_[i].x = cx + radius_ * SDL_cosf(angle);
        points_[i].y = cy + radius_ * SDL_sinf(angle);
    }

    SDL_RenderLines(renderer, points_.data(), circleSegments);
}

