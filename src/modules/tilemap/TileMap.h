#ifndef TILEMAP_H
#define TILEMAP_H

#include <vector>
#include <string>
#include "tinyxml2.h"

#include "TileLayer.h"
#include "Tileset.h"
#include "ObjectLayer.h"
#include "MySprite.h"

using namespace tinyxml2;

class TileMap {
    private:
        int tileWidth;
        int tileHeight;
        int width;
        int height;
        int collisionIndex;
        std::vector<Tileset> tilesets;
        std::vector<TileLayer> layers;
        std::vector<ObjectLayer> spawnLayers;
    
    public:
        bool loadFromFile(const string& path);
        void processTilesets(XMLElement* mapNode);
        void processLayers(XMLElement* mapNode);
        void processSpawns(XMLElement* mapNode);
        const ObjectLayer* getSpawnLayer() const;
        bool isCollision(Vector2 position);
        void render(Engine2D* engine2D, std::vector<int> zIndexes);
};

#endif /* TILEMAP_H */