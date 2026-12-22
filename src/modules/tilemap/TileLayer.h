#ifndef TILELAYER_H
#define TILELAYER_H

#include "Tileset.h"
#include "Engine2D.h"

class TileLayer {
    public:
        std::string name;
        bool visible;
        int width;
        int height;
        int zIndex;
        std::vector<vector<int>> tiles;

        void render(Engine2D* engine2D, const std::vector<Tileset>& tilesets);
};

#endif /* TILELAYER_H */