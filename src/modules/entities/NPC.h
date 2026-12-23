#ifndef NPC_H
#define NPC_H

#include <string>
#include "Unit.h"

enum class NPCRole {
    Blacksmith,
    Worker,
    Villager
};

namespace NPCConfig {
    // Spritesheet configs
        inline Anim::SheetConfig getWorkSheet(NPCRole role) {
        switch (role) {
            case NPCRole::Blacksmith:
                return { "blacksmith_work", 12, 210, 237, 0.08f };
            case NPCRole::Worker:
                return { "worker_work", 12, 210, 237, 0.08f };
            case NPCRole::Villager:
            default:
                return { "villager_idle", 12, 210, 237, 0.12f };
        }
    }

    // Common scale
    constexpr float TARGET_HEIGHT = 180.f;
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
