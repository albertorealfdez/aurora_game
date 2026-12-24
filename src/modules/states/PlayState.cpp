#include "AssetConfig.h"
#include "PlayState.h"
#include "Game.h"
#include "Level1Scene.h"

PlayState::PlayState(Game* game) : State(game) {
    sceneManager = new SceneManager();
}

PlayState::~PlayState() {
    delete player;
}

void PlayState::init(Engine2D* engine2D) {
    initTextures(engine2D);

    sceneManager->changeScene(new Level1Scene());
    sceneManager->processPending();
    sceneManager->getCurrentScene()->init(engine2D);

    Vector2 playerPosition = sceneManager->getCurrentScene()->getPlayerSpawn();
    player = new Player(playerPosition);
    player->init(engine2D);
    sceneManager->getCurrentScene()->setPlayer(player);
}

void PlayState::initTextures(Engine2D* engine2D) {
    engine2D->loadTexture(Asset::Player::IDLE.config.texture, Asset::Player::IDLE.path);
    engine2D->loadTexture(Asset::Player::WALK.config.texture, Asset::Player::WALK.path);
    engine2D->loadTexture(Asset::Soldier::IDLE.config.texture, Asset::Soldier::IDLE.path);
    engine2D->loadTexture(Asset::Soldier::WALK.config.texture, Asset::Soldier::WALK.path);
    engine2D->loadTexture(Asset::NPC::BLACKSMITH_WORK.config.texture, Asset::NPC::BLACKSMITH_WORK.path);
}

Vector2 PlayState::getCameraTarget() const {
    return sceneManager->getCurrentScene()->getCameraTarget();
}

void PlayState::handleInput(InputManager& inputManager) {
    sceneManager->getCurrentScene()->handleInput(inputManager);
}

void PlayState::update(float dt) {
    sceneManager->getCurrentScene()->update(dt);
}

void PlayState::render(Engine2D* engine2D, float alpha) {
    sceneManager->getCurrentScene()->render(engine2D, alpha);
}