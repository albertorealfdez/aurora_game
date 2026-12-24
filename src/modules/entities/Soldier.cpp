#include <cmath>
#include "Soldier.h"
#include "AssetConfig.h"

Soldier::Soldier(Vector2 initialPosition) : Unit(initialPosition) {
    speed = 180.f;
    collider = SoldierConfig::COLLIDER;
}

void Soldier::init(Engine2D* engine2D) {
    animator->setTextureGetter(
        [engine2D](const std::string& id) {
            return engine2D->getTexture(id);
        }
    );

    initSprite(engine2D);
    registerAnimations(UnitState::Idle, Asset::Soldier::IDLE.config);
    registerAnimations(UnitState::Walk, Asset::Soldier::WALK.config);

    setState(UnitState::Idle);
    updateAnimation();
}

void Soldier::initSprite(Engine2D* engine2D) {
    Texture* idleTex = engine2D->getTexture(Asset::Soldier::IDLE.config.texture);
    if (!idleTex) {
        throw std::runtime_error(
            std::string("ERROR: textura '") + Asset::Soldier::IDLE.config.texture + "' no encontrada en Player::init"
        );
    }

    Texture* walkTex = engine2D->getTexture(Asset::Soldier::WALK.config.texture);
    if (!walkTex) {
        throw std::runtime_error(
            std::string("ERROR: textura '") + Asset::Soldier::WALK.config.texture + "' no encontrada en Player::init"
        );
    }

    mySprite = new MySprite(idleTex);
    float scale = SoldierConfig::TARGET_HEIGHT / Asset::Soldier::WALK.config.frameHeight;
    mySprite->setScale(scale, scale);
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