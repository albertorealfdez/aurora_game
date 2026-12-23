#include "Unit.h"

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

void Unit::registerAnimations(const std::string& state, const Anim::SheetConfig& sheet) {
    animator->addAnimation(
        Anim::makeAnimationKey(state, Anim::Direction::DOWN),
        Anim::makeRowAnimation(sheet, Anim::Direction::DOWN)
    );
    animator->addAnimation(
        Anim::makeAnimationKey(state, Anim::Direction::RIGHT),
        Anim::makeRowAnimation(sheet, Anim::Direction::RIGHT)
    );
    animator->addAnimation(
        Anim::makeAnimationKey(state, Anim::Direction::UP),
        Anim::makeRowAnimation(sheet, Anim::Direction::UP)
    );
    animator->addAnimation(
        Anim::makeAnimationKey(state, Anim::Direction::LEFT),
        Anim::makeRowAnimation(sheet, Anim::Direction::LEFT)
    );
}

void Unit::updateAnimation() {
    std::string stateName = "idle";

    switch (state) {
        case UnitState::Idle:
            stateName = "idle";
            break;
        case UnitState::Walk:
            stateName = "walk";
            break;
        case UnitState::Attack:
            stateName = "attack";
            break;
        case UnitState::Work:
            stateName = "work";
            break;
        case UnitState::Die:
            stateName = "die";
            break;
    }
    animator->play(Anim::makeAnimationKey(stateName, direction));
}
