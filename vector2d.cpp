#include "point2d.h"

Vector2::Vector2(float x, float y) : x(x), y(y) {}

Vector2& Vector2::operator+=(const Vector2& other) {
    x += other.x;
    y += other.y;

    return *this;
}


