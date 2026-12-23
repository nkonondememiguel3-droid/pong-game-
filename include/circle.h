#ifndef CIRCLE_H
#define CIRCLE_H

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

#include <array>
#include <cstdint>

constexpr int circleSegments = 900;

struct Circle {
   public:
    Circle(float radius);

    void drawCircle(SDL_Renderer* renderer ,float cx, float cy);

    const std::array<SDL_FPoint, circleSegments>& getCirclePoints() { return this->points_; }

   private:
    float radius_;
    std::array<SDL_FPoint, circleSegments> points_;
};

#endif  // CIRCLE_H

