#ifndef LEVEL1_SCENE_H
#define LEVEL1_SCENE_H

#include "Scene.h"
#include "Player.h"
#include "Soldier.h"
#include "NPC.h"
#include "TileMap.h"
#include "ObjectLayer.h"

class Level1Scene: public Scene{
    private:
        Player* player;
        TileMap tilemap;
        std::vector<Soldier*> soldiers;
        std::vector<NPC*> npcs;
        
    public:
        Level1Scene();
        
        void init(Engine2D* engine2D) override;
        Vector2 getCameraTarget() const override;
        void setPlayer(Player* player) override;
        Vector2 getPlayerSpawn() const override;
        bool isBlocked(const Unit* unit, const Rect& nextBox) const override;
        
        void handleInput(InputManager& inputManager) override;
        void update(float dt) override;
        void render(Engine2D* engine2D, float alpha) override;
};

#endif /* LEVEL1_SCENE_H */