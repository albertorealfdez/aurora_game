#include "Level1Scene.h"

Level1Scene::Level1Scene() {
}

void Level1Scene::init(Engine2D* engine2D) {
    tilemap.loadFromFile("assets/maps/alnior.tmx"); // TODO: move to config

    const ObjectLayer* spawnLayer = tilemap.getSpawnLayer();
    if (!spawnLayer) return;

    for (const Object& spawn : spawnLayer->objects) {
        if (spawn.type == "soldier") {
            Soldier* soldier = new Soldier({spawn.position.x, spawn.position.y});
            soldier->init(engine2D);
            soldiers.push_back(soldier);
        } else if (spawn.type == "worker") {
            NPC* npc = new NPC(spawn.position, spawn.name, NPCRole::Blacksmith);
            npc->init(engine2D);
            npcs.push_back(npc);
        }
    }
}

Vector2 Level1Scene::getCameraTarget() const {
    return player->getCurrentPosition();
}

void Level1Scene::setPlayer(Player* player) {
    this->player = player;
}

Vector2 Level1Scene::getPlayerSpawn() const {
    const ObjectLayer* spawnLayer = tilemap.getSpawnLayer();
    Vector2 playerSpawn = {0.f, 0.f};

    if (!spawnLayer) return playerSpawn;

    for (const Object& spawn : spawnLayer->objects) {
        if (spawn.type == "player") {
            playerSpawn = { spawn.position.x, spawn.position.y };
        }
    }

    return playerSpawn;
}

bool Level1Scene::isBlocked(const Unit* unit, const Rect& nextHitbox) const {
    for (const NPC* npc : npcs) {
        if (npc != unit && nextHitbox.intersects(npc->getHitbox())) {
            return true;
        }
    }

    for (const Soldier* soldier : soldiers) {
        if (soldier != unit && nextHitbox.intersects(soldier->getHitbox())) {
            return true;
        }
    }

    if (player != unit && nextHitbox.intersects(player->getHitbox())) {
        return true;
    }

    return false;
}

void Level1Scene::handleInput(InputManager& inputManager) {
    player->handleInput(inputManager);
}

void Level1Scene::update(float dt) {
    player->update(dt);
    Rect nextPlayerBox = player->getNextHitbox();

    if (!tilemap.isCollision(player->getNextPosition()) && !isBlocked(player, nextPlayerBox)) {
        player->applyMovement();
    }

    for (Soldier* soldier : soldiers) {
        soldier->update(dt);
    }

    for (NPC* npc : npcs) {
        npc->update(dt);
    }
}

void Level1Scene::render(Engine2D* engine2D, float alpha) {
    tilemap.render(engine2D, {0, 1, 2});
    player->render(engine2D, alpha);
    engine2D->drawDebugRect(player->getHitbox()); // Debug hitbox

    for (Soldier* soldier: soldiers) {
        soldier->render(engine2D, alpha);
        engine2D->drawDebugRect(soldier->getHitbox());
    }

    for (NPC* npc: npcs) {
        npc->render(engine2D, alpha);
        engine2D->drawDebugRect(npc->getHitbox());
    }
    tilemap.render(engine2D, {3});
}