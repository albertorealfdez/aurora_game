#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"

namespace PlayerConfig {
    // Direction rows order
    enum class Direction {
        DOWN       = 0,
        DOWN_RIGHT = 1,
        RIGHT      = 2,
        UP_RIGHT   = 3,
        UP         = 4,
        UP_LEFT    = 5,
        LEFT       = 6,
        DOWN_LEFT  = 7
    };

    struct SheetConfig {
        const char* texture;
        int columns;
        int frameWidth;
        int frameHeight;
        float duration;
    };

    // Spritesheet configs
    constexpr SheetConfig WALK   = { "player_walk",   12, 232, 246, 0.08f };
    // constexpr SheetConfig IDLE   = { "player_idle",    4, 232, 246, 0.15f };
    // constexpr SheetConfig ATTACK = { "player_attack",  8, 232, 246, 0.07f };
    
    // Common scale
    constexpr float TARGET_HEIGHT = 180.f;

    constexpr float SCALE = TARGET_HEIGHT / WALK.frameHeight;

    // Animation names
    constexpr const char* ANIM_WALK_DOWN  = "walk_down";
    constexpr const char* ANIM_WALK_RIGHT = "walk_right";
    constexpr const char* ANIM_WALK_UP    = "walk_up";
    constexpr const char* ANIM_WALK_LEFT  = "walk_left";
}

enum class PlayerState {
    Idle,
    WalkRight,
    WalkDown,
    WalkLeft,
    WalkUp
};

class Player: public Entity {
    private:
        float speed;
        PlayerState state;

    public:
        Player();
        Player(Vector2 initialPostion);
        
        void init(Engine2D* engine2D) override;
        MySprite& getMySprite() override;
        Vector2 getCurrentPosition() override;

        float getSpeed();
        void setSpeed(float speed);
        void setState(PlayerState newState);
        Vector2 getNextPosition();
        void applyMovement();
        
        void handleInput(InputManager& inputManager);
        void update(float dt) override;
        void render(Engine2D* engine2D, float alpha) override;
};

#endif /* PLAYER_H */
