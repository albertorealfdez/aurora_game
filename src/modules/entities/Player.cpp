#include <cmath>
#include "Player.h"
#include "AssetConfig.h"

Player::Player(Vector2 initialPosition) : Unit(initialPosition) {
    speed = 180.f;
    collider = PlayerConfig::COLLIDER;
}

void Player::init(Engine2D* engine2D) {
    animator->setTextureGetter(
        [engine2D](const std::string& id) {
            return engine2D->getTexture(id);
        }
    );

    initSprite(engine2D);
    registerAnimations(UnitState::Idle, Asset::Player::IDLE.config);
    registerAnimations(UnitState::Walk, Asset::Player::WALK.config);

    setState(UnitState::Idle);
    updateAnimation();
}

void Player::initSprite(Engine2D* engine2D) {
    Texture* idleTex = engine2D->getTexture(Asset::Player::IDLE.config.texture);
    if (!idleTex) {
        throw std::runtime_error(
            std::string("ERROR: textura '") + Asset::Player::IDLE.config.texture + "' no encontrada en Player::init"
        );
    }

    Texture* walkTex = engine2D->getTexture(Asset::Player::WALK.config.texture);
    if (!walkTex) {
        throw std::runtime_error(
            std::string("ERROR: textura '") + Asset::Player::WALK.config.texture + "' no encontrada en Player::init"
        );
    }

    mySprite = new MySprite(idleTex);
    float scale = PlayerConfig::TARGET_HEIGHT / Asset::Player::WALK.config.frameHeight;
    mySprite->setScale(scale, scale);
}

// TODO: change to set real diagonal movement
void Player::handleInput(InputManager& inputManager) {
    // Pressed key states
    if (inputManager.isKeyPressed(Key::D)) {
        setState(UnitState::Walk);
        setDirection(Anim::Direction::RIGHT);
    }
    if (inputManager.isKeyPressed(Key::A)) {
        setState(UnitState::Walk);
        setDirection(Anim::Direction::LEFT);
    }
    if (inputManager.isKeyPressed(Key::W)) {
        setState(UnitState::Walk);
        setDirection(Anim::Direction::UP);
    }
    if (inputManager.isKeyPressed(Key::S)) {
        setState(UnitState::Walk);
        setDirection(Anim::Direction::DOWN);
    }

    // Released key states
    if (
        inputManager.isKeyReleased(Key::D) ||
        inputManager.isKeyReleased(Key::A) ||
        inputManager.isKeyReleased(Key::W) ||
        inputManager.isKeyReleased(Key::S)
    ) {
        setState(UnitState::Idle);
    }
}

void Player::update(float dt) {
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

void Player::render(Engine2D* engine2D, float alpha) {
    Vector2 interpolated = position.interpolate(alpha);
     
    mySprite->setPosition(interpolated.x, interpolated.y);
    animator->applyFrame(*mySprite);

    engine2D->drawSprite(getMySprite());
}