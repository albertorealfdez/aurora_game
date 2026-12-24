#ifndef SOLDIER_H
#define SOLDIER_H

#include "Unit.h"

namespace SoldierConfig {
    constexpr float TARGET_HEIGHT = 170.f;
    constexpr Collider COLLIDER = { -30.f, -30.f, 60.f, 20.f };
}

class Soldier : public Unit {
    public:
        Soldier(Vector2 initialPosition);

        void init(Engine2D* engine2D) override;
        void initSprite(Engine2D* engine2D) override;

        void update(float dt) override;
        void render(Engine2D* engine2D, float alpha) override;
};

#endif /* SOLDIER_H */