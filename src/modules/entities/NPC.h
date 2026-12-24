#ifndef NPC_H
#define NPC_H

#include <string>
#include "Unit.h"
#include "AssetConfig.h"

enum class NPCRole {
    Blacksmith
};

namespace NPCConfig {
    // Spritesheet configs
    inline Anim::SheetConfig getWorkSheet(NPCRole role) {
        switch (role) {
            case NPCRole::Blacksmith:
                return Asset::NPC::BLACKSMITH_WORK.config;
            default:
                return Asset::NPC::BLACKSMITH_WORK.config; // TODO: change for default
        }
    }

    // Common scale
    constexpr float TARGET_HEIGHT = 160.f;
    constexpr Collider COLLIDER = { -40.f, -30.f, 60.f, 20.f };
}

class NPC : public Unit {
    private:
        std::string name;
        NPCRole role;

    public:
        NPC(Vector2 initialPosition, const std::string& name, NPCRole role);

        void init(Engine2D* engine2D) override;
        void initSprite(Engine2D* engine2D) override;

        const std::string& getName() const;
        NPCRole getRole() const;

        void update(float dt) override;
        void render(Engine2D* engine2D, float alpha) override;
};

#endif /* NPC_H */
