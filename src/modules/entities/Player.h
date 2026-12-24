#ifndef PLAYER_H
#define PLAYER_H

#include "Unit.h"
#include "Collider.h"

namespace PlayerConfig {
    constexpr float TARGET_HEIGHT = 190.f;
    constexpr Collider COLLIDER = { -30.f, -50.f, 60.f, 20.f };
}

class Player: public Unit {
    public:
        Player(Vector2 initialPostion);
        
        void init(Engine2D* engine2D) override;
        void initSprite(Engine2D* engine2D) override;

        void handleInput(InputManager& inputManager);
        void update(float dt) override;
        void render(Engine2D* engine2D, float alpha) override;
};

#endif /* PLAYER_H */
