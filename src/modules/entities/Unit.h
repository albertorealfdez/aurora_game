#ifndef UNIT_H
#define UNIT_H

#include "Entity.h"
#include "Collider.h"
#include "Rect.h"

enum class UnitState {
    Idle,
    Walk,
    Attack,
    Die,
    Work
};

class Unit : public Entity {
    protected:
        UnitState state = UnitState::Idle;
        Anim::Direction direction = Anim::Direction::DOWN;
        Collider collider;
        float dx = 0.f;
        float dy = 0.f;
        float speed = 180.f;
        float health = 100.f;

    public:
        Unit(Vector2 initialPosition);

        MySprite& getMySprite() override;
        Vector2 getCurrentPosition() override;

        float getSpeed() const;
        void setSpeed(float speed);
        void setState(UnitState newState);
        void setDirection(Anim::Direction newDirection);

        Vector2 getNextPosition() const;
        void applyMovement();
        void registerAnimations(UnitState state, const Anim::SheetConfig& sheet);
        void updateAnimation();

        Rect getHitbox() const;
        Rect getNextHitbox() const;

        void init(Engine2D* engine2D) override = 0;
        void initSprite(Engine2D* engine2D) override = 0;
        void update(float dt) override = 0;
        void render(Engine2D* engine2D, float alpha) override = 0;
};

#endif /* UNIT_H */
