#ifndef POINT2D_H
#define POINT2D_H

struct Vector2 {
    float x = 0.0f, y = 0.0f;

    Vector2(float x, float y);

    Vector2& operator+=(const Vector2& other);
};

inline Vector2 operator*(const Vector2& v, float s) { return {v.x * s, v.y * s}; }

#endif  // POINT2D_H

