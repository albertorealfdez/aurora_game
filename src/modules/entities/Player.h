#ifndef PLAYER_H
#define PLAYER_H

#include "Unit.h"

namespace PlayerConfig {
    // Spritesheet configs
    constexpr Anim::SheetConfig WALK   = { "player_walk",   12, 232, 246, 0.08f };
    
    // Common scale
    constexpr float TARGET_HEIGHT = 180.f;
    constexpr float SCALE = TARGET_HEIGHT / WALK.frameHeight;

    // Animation names
    constexpr const char* ANIM_WALK_DOWN  = "player_walk_down";
    constexpr const char* ANIM_WALK_RIGHT = "player_walk_right";
    constexpr const char* ANIM_WALK_UP    = "player_walkup";
    constexpr const char* ANIM_WALK_LEFT  = "player_walkleft";
}

class Player: public Unit {
    public:
        Player(Vector2 initialPostion);
        
        void init(Engine2D* engine2D) override;
        void handleInput(InputManager& inputManager);
        void update(float dt) override;
        void render(Engine2D* engine2D, float alpha) override;
};

#endif /* PLAYER_H */
