#ifndef SOLDIER_H
#define SOLDIER_H

#include "Unit.h"

namespace SoldierConfig {
    // Spritesheet configs
    constexpr Anim::SheetConfig WALK   = { "soldier_walk",   12, 232, 246, 0.08f };

    // Common scale
    constexpr float TARGET_HEIGHT = 180.f;
    constexpr float SCALE = TARGET_HEIGHT / WALK.frameHeight;
    
    // Animation names
    constexpr const char* ANIM_WALK_DOWN  = "soldier_walk_down";
    constexpr const char* ANIM_WALK_RIGHT = "soldier_walk_right";
    constexpr const char* ANIM_WALK_UP    = "soldier_walk_up";
    constexpr const char* ANIM_WALK_LEFT  = "soldier_walk_left";
}

class Soldier : public Unit {
    public:
        Soldier(Vector2 initialPosition);

        void init(Engine2D* engine2D) override;
        void handleInput(InputManager& inputManager);
        void update(float dt) override;
        void render(Engine2D* engine2D, float alpha) override;
};

#endif /* SOLDIER_H */