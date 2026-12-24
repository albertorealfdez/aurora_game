#include "Unit.h"

static std::string stateToString(UnitState state) {
    switch (state) {
        case UnitState::Idle:   return "idle";
        case UnitState::Walk:   return "walk";
        case UnitState::Attack: return "attack";
        case UnitState::Work:   return "work";
        case UnitState::Die:    return "die";
    }
    return "idle";
}

Unit::Unit(Vector2 initialPosition) {
    position.current = initialPosition;
    position.last = position.current;
    speed = 180.f;
    mySprite = nullptr;
    animator = new Animator();
}

MySprite& Unit::getMySprite() {
    return *mySprite;
}

Vector2 Unit::getCurrentPosition() {
    return position.current;
}

float Unit::getSpeed() const {
    return speed;
}

void Unit::setSpeed(float speed) {
    this->speed = speed;
}

void Unit::setState(UnitState newState) {
    state = newState;
}

void Unit::setDirection(Anim::Direction newDirection) {
    direction = newDirection;
}

Vector2 Unit::getNextPosition() const {
    return {
        position.current.x + dx,
        position.current.y + dy
    };
}

void Unit::applyMovement() {
    position.last = position.current;
    position.current.x += dx;
    position.current.y += dy;
}

void Unit::registerAnimations(UnitState state, const Anim::SheetConfig& sheet) {
    std::string stateName = stateToString(state);

    animator->addAnimation(
        Anim::makeAnimationKey(stateName, Anim::Direction::DOWN),
        Anim::makeRowAnimation(sheet, Anim::Direction::DOWN)
    );
    animator->addAnimation(
        Anim::makeAnimationKey(stateName, Anim::Direction::RIGHT),
        Anim::makeRowAnimation(sheet, Anim::Direction::RIGHT)
    );
    animator->addAnimation(
        Anim::makeAnimationKey(stateName, Anim::Direction::UP),
        Anim::makeRowAnimation(sheet, Anim::Direction::UP)
    );
    animator->addAnimation(
        Anim::makeAnimationKey(stateName, Anim::Direction::LEFT),
        Anim::makeRowAnimation(sheet, Anim::Direction::LEFT)
    );
}

void Unit::updateAnimation() {
    animator->play(Anim::makeAnimationKey(stateToString(state), direction));
}

Rect Unit::getHitbox() const {
    return Rect(
        position.current.x + collider.offsetX,
        position.current.y + collider.offsetY,
        collider.width,
        collider.height
    );
}

Rect Unit::getNextHitbox() const {
    Vector2 nextPosition = getNextPosition();
    return Rect(
        nextPosition.x + collider.offsetX,
        nextPosition.y + collider.offsetY,
        collider.width,
        collider.height
    );
}