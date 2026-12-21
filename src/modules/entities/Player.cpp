#include <cmath>
#include "Player.h"

static Animation makeRowAnimation(const PlayerConfig::SheetConfig& sheet, PlayerConfig::Direction dir) {
    Animation anim;
    anim.textureName = sheet.texture;
    anim.columns     = sheet.columns;
    anim.frameWidth  = sheet.frameWidth;
    anim.frameHeight = sheet.frameHeight;
    anim.duration    = sheet.duration;

    int start = static_cast<int>(dir) * sheet.columns;
    for (int i = 0; i < sheet.columns; ++i) {
        anim.frames.push_back(start + i);
    }
    return anim;
}

Player::Player() {
    position.current = {1280/2.f, 720/2.f};  // TODO: move to config?
    position.last = position.current;
    speed = 180.f;
    mySprite = nullptr;
    animator = new Animator();
}

Player::Player(Vector2 initialPostion) {
    position.current = initialPostion;
    position.last = position.current;
    speed = 180.f;
    mySprite = nullptr;
    animator = new Animator();
}


void Player::init(Engine2D* engine2D) {
    animator->setTextureGetter(
        [engine2D](const std::string& id) {
            return engine2D->getTexture(id);
        }
    );

    Texture* walkTex = engine2D->getTexture("player_walk");
    if (!walkTex) {
        throw std::runtime_error("ERROR: textura 'player_walk' no encontrada en Player::init");
    }
    mySprite = new MySprite(walkTex);
    mySprite->setScale(PlayerConfig::SCALE, PlayerConfig::SCALE);

    animator->addAnimation(PlayerConfig::ANIM_WALK_DOWN,  makeRowAnimation(PlayerConfig::WALK, PlayerConfig::Direction::DOWN));
    animator->addAnimation(PlayerConfig::ANIM_WALK_RIGHT, makeRowAnimation(PlayerConfig::WALK, PlayerConfig::Direction::RIGHT));
    animator->addAnimation(PlayerConfig::ANIM_WALK_UP,    makeRowAnimation(PlayerConfig::WALK, PlayerConfig::Direction::UP));
    animator->addAnimation(PlayerConfig::ANIM_WALK_LEFT,  makeRowAnimation(PlayerConfig::WALK, PlayerConfig::Direction::LEFT));

    animator->play(PlayerConfig::ANIM_WALK_DOWN);
    setState(PlayerState::Idle);
}

MySprite& Player::getMySprite() {
    return *mySprite;
}

Vector2 Player::getCurrentPosition() {
    return position.current;
}

float Player::getSpeed() {
    return speed;
}

void Player::setSpeed(float speed) {
    this->speed = speed;
}

void Player::setState(PlayerState newState) {
    state = newState;
}

// TODO: change to set real diagonal movement
void Player::handleInput(InputManager& inputManager) {
    // Pressed key states
    if (inputManager.isKeyPressed(Key::D)) {
        setState(PlayerState::WalkRight);
    }
    if (inputManager.isKeyPressed(Key::A)) {
        setState(PlayerState::WalkLeft);
    }
    if (inputManager.isKeyPressed(Key::W)) {
        setState(PlayerState::WalkUp);
    }
    if (inputManager.isKeyPressed(Key::S)) {
        setState(PlayerState::WalkDown);
    }

    // Released key states
    if (inputManager.isKeyReleased(Key::D) || inputManager.isKeyReleased(Key::A)) {
        setState(PlayerState::Idle);
    }
    if (inputManager.isKeyReleased(Key::W) || inputManager.isKeyReleased(Key::S)) {
        setState(PlayerState::Idle);
    }
}

Vector2 Player::getNextPosition() {
    return {
        position.current.x + dx,
        position.current.y + dy
    };
}

void Player::applyMovement() {
    position.last =  position.current;
    position.current.x += dx;
    position.current.y += dy;
}

void Player::update(float dt) {
    dx = 0.f;
    dy = 0.f;

    switch (state) {
        case PlayerState::Idle:
            animator->pause();
            break;
        
        case PlayerState::WalkRight:
            animator->play(PlayerConfig::ANIM_WALK_RIGHT);
            dx += 1.f;
            break;

        case PlayerState::WalkLeft:
            animator->play(PlayerConfig::ANIM_WALK_LEFT);
            dx -= 1.f;
            break;

        case PlayerState::WalkUp:
            animator->play(PlayerConfig::ANIM_WALK_UP);
            dy -= 1.f;
            break;

        case PlayerState::WalkDown:
            animator->play(PlayerConfig::ANIM_WALK_DOWN);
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

void Player::render(Engine2D* engine2D, float alpha) {
    Vector2 interpolated = position.interpolate(alpha);
     
    mySprite->setPosition(interpolated.x, interpolated.y);
    animator->applyFrame(*mySprite);

    engine2D->drawSprite(getMySprite());
}