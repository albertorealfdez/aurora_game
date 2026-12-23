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

    initSprite(engine2D);
    registerAnimations("idle", SoldierConfig::IDLE);
    registerAnimations("walk", SoldierConfig::WALK);

    setState(UnitState::Idle);
    updateAnimation();
}

void Soldier::initSprite(Engine2D* engine2D) {
    Texture* idleTex = engine2D->getTexture("soldier_idle");
    if (!idleTex) {
        throw std::runtime_error("ERROR: textura 'soldier_idle' no encontrada en Soldier::init");
    }

    Texture* walkTex = engine2D->getTexture("soldier_walk");
    if (!walkTex) {
        throw std::runtime_error("ERROR: textura 'soldier_walk' no encontrada en Soldier::init");
    }
    mySprite = new MySprite(idleTex);
    mySprite->setScale(SoldierConfig::SCALE, SoldierConfig::SCALE);
}

void Soldier::update(float dt) {
    dx = 0.f;
    dy = 0.f;

    if (state == UnitState::Walk) {
        switch (direction) {
            case Anim::Direction::RIGHT: dx += 1.f; break;
            case Anim::Direction::LEFT:  dx -= 1.f; break;
            case Anim::Direction::UP:    dy -= 1.f; break;
            case Anim::Direction::DOWN:  dy += 1.f; break;
            default: break;
        }
    }

    float length = sqrt(dx*dx + dy*dy);

    if (length > 0) {
        dx = (dx / length) * speed * dt;
        dy = (dy / length) * speed * dt;
    }
    
    updateAnimation();
    animator->update(dt);
}

void Soldier::render(Engine2D* engine2D, float alpha) {
    Vector2 interpolated = position.interpolate(alpha);
     
    mySprite->setPosition(interpolated.x, interpolated.y);
    animator->applyFrame(*mySprite);

    engine2D->drawSprite(getMySprite());
}