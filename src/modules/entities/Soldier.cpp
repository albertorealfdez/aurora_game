#include <cmath>
#include "Soldier.h"

Soldier::Soldier(Vector2 initialPosition) : Unit(initialPosition) {
    speed = 180.f;
}

void Soldier::init(Engine2D* engine2D) {
    animator->setTextureGetter(
        [engine2D](const std::string& id) {
            return engine2D->getTexture(id);
        }
    );

    Texture* walkTex = engine2D->getTexture("soldier_walk");
    if (!walkTex) {
        throw std::runtime_error("ERROR: textura 'soldier_walk' no encontrada en Soldier::init");
    }
    mySprite = new MySprite(walkTex);
    mySprite->setScale(SoldierConfig::SCALE, SoldierConfig::SCALE);

    animator->addAnimation(SoldierConfig::ANIM_WALK_DOWN,  Anim::makeRowAnimation(SoldierConfig::WALK, static_cast<int>(Anim::Direction::DOWN)));
    animator->addAnimation(SoldierConfig::ANIM_WALK_RIGHT, Anim::makeRowAnimation(SoldierConfig::WALK, static_cast<int>(Anim::Direction::RIGHT)));
    animator->addAnimation(SoldierConfig::ANIM_WALK_UP,    Anim::makeRowAnimation(SoldierConfig::WALK, static_cast<int>(Anim::Direction::UP)));
    animator->addAnimation(SoldierConfig::ANIM_WALK_LEFT,  Anim::makeRowAnimation(SoldierConfig::WALK, static_cast<int>(Anim::Direction::LEFT)));

    animator->play(SoldierConfig::ANIM_WALK_DOWN);
    setState(UnitState::Idle);
}

// TODO: change to set real diagonal movement
void Soldier::handleInput(InputManager& inputManager) {
    // Pressed key states
    if (inputManager.isKeyPressed(Key::D)) {
        setState(UnitState::WalkRight);
    }
    if (inputManager.isKeyPressed(Key::A)) {
        setState(UnitState::WalkLeft);
    }
    if (inputManager.isKeyPressed(Key::W)) {
        setState(UnitState::WalkUp);
    }
    if (inputManager.isKeyPressed(Key::S)) {
        setState(UnitState::WalkDown);
    }

    // Released key states
    if (inputManager.isKeyReleased(Key::D) || inputManager.isKeyReleased(Key::A)) {
        setState(UnitState::Idle);
    }
    if (inputManager.isKeyReleased(Key::W) || inputManager.isKeyReleased(Key::S)) {
        setState(UnitState::Idle);
    }
}

void Soldier::update(float dt) {
    dx = 0.f;
    dy = 0.f;

    switch (state) {
        case UnitState::Idle:
            animator->pause();
            break;
        
        case UnitState::WalkRight:
            animator->play(SoldierConfig::ANIM_WALK_RIGHT);
            dx += 1.f;
            break;

        case UnitState::WalkLeft:
            animator->play(SoldierConfig::ANIM_WALK_LEFT);
            dx -= 1.f;
            break;

        case UnitState::WalkUp:
            animator->play(SoldierConfig::ANIM_WALK_UP);
            dy -= 1.f;
            break;

        case UnitState::WalkDown:
            animator->play(SoldierConfig::ANIM_WALK_DOWN);
            dy += 1.f;
            break;
        default:
            break;
    }

    float length = sqrt(dx*dx + dy*dy);

    if (length > 0) {
        dx = (dx / length) * speed * dt;
        dy = (dy / length) * speed * dt;
    }
    
    animator->update(dt);
}

void Soldier::render(Engine2D* engine2D, float alpha) {
    Vector2 interpolated = position.interpolate(alpha);
     
    mySprite->setPosition(interpolated.x, interpolated.y);
    animator->applyFrame(*mySprite);

    engine2D->drawSprite(getMySprite());
}