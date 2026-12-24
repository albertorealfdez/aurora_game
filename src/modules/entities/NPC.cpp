#include <stdexcept>
#include "NPC.h"

NPC::NPC(Vector2 initialPosition, const std::string& name, NPCRole role): Unit(initialPosition), name(name), role(role) {
    speed = 100.f;
    collider = NPCConfig::COLLIDER;
}

void NPC::init(Engine2D* engine2D) {
    animator->setTextureGetter(
        [engine2D](const std::string& id) {
            return engine2D->getTexture(id);
        }
    );

    initSprite(engine2D);

    Anim::SheetConfig workSheet = NPCConfig::getWorkSheet(role);
    registerAnimations(UnitState::Work, workSheet);

    setDirection(Anim::Direction::DOWN);
    setState(UnitState::Work);
    updateAnimation();
}

void NPC::initSprite(Engine2D* engine2D) {
    Anim::SheetConfig workSheet = NPCConfig::getWorkSheet(role);

    Texture* workTex = engine2D->getTexture(workSheet.texture);
    if (!workTex) {
        throw std::runtime_error(
            std::string("ERROR: textura '") + workSheet.texture + "' no encontrada en NPC::init"
        );
    }

    float scale = NPCConfig::TARGET_HEIGHT / workSheet.frameHeight;
    mySprite = new MySprite(workTex);
    mySprite->setScale(scale, scale);
}

const std::string& NPC::getName() const {
    return name;
}

NPCRole NPC::getRole() const {
    return role;
}

void NPC::update(float dt) {
    dx = 0.f;
    dy = 0.f;

    updateAnimation();
    animator->update(dt);
}

void NPC::render(Engine2D* engine2D, float alpha) {
    Vector2 interpolated = position.interpolate(alpha);

    mySprite->setPosition(interpolated.x, interpolated.y);
    animator->applyFrame(*mySprite);

    engine2D->drawSprite(getMySprite());
}
