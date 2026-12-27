#ifndef BALL_H
#define BALL_H

#include <SDL3/SDL_render.h>

#include "vector2d.h"

struct Ball {
   public:
    Ball(SDL_Texture* texture, const Vector2& position);

    void update(float delta, float boundaryWidth, float boundaryHeight);
    void draw(SDL_Renderer* renderer) const;

    Vector2 getPosition() const { return position_; }
    void setPosition(const Vector2& newPos) {
        position_.x = newPos.x;
        position_.y = newPos.y;
    }

   private:
    Vector2 position_;
    Vector2 velocity_;

    static constexpr float size_ = 32.0f;

    SDL_Texture* ballTexture_;
};

#endif /* BALL_H */

