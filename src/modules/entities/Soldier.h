#ifndef SOLDIER_H
#define SOLDIER_H

#include "Unit.h"

namespace SoldierConfig {
    // Spritesheet configs
    constexpr Anim::SheetConfig IDLE   = { "soldier_idle",   12, 261, 206, 0.08f };
    constexpr Anim::SheetConfig WALK   = { "soldier_walk",   12, 261, 206, 0.08f };
    
    // Common scale
    constexpr float TARGET_HEIGHT = 170.f;
    constexpr float SCALE = TARGET_HEIGHT / WALK.frameHeight;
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