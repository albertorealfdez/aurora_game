#ifndef ASSET_CONFIG_H
#define ASSET_CONFIG_H

#include "Animation.h"

namespace Asset {
    struct SheetAsset {
        const char* path;
        Anim::SheetConfig config;
    };

    namespace Player {
        constexpr SheetAsset IDLE = {
            "assets/sprites/player_idle.png",
            { "player_idle", 12, 232, 246, 0.08f }
        };
        constexpr SheetAsset WALK = {
            "assets/sprites/player_walk.png",
            { "player_walk", 12, 232, 246, 0.08f }
        };
    }

    namespace Soldier {
        constexpr SheetAsset IDLE = {
            "assets/sprites/soldier_idle.png",
            { "soldier_idle",   12, 261, 206, 0.08f }
        };
        constexpr SheetAsset WALK = {
            "assets/sprites/soldier_walk.png",
            { "soldier_walk",   12, 261, 206, 0.08f }
        };
    }

    namespace NPC {
        constexpr SheetAsset BLACKSMITH_WORK = {
            "assets/sprites/blacksmith_work.png",
            { "blacksmith_work", 12, 210, 237, 0.08f }
        };
    }
}

#endif /* ASSET_CONFIG_H */