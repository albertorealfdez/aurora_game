#include <iostream>
#include "MySprite.h"

MySprite::MySprite() : texture(nullptr) {
    
}

const sf::Sprite& MySprite::getSFMLSprite() const {
    return sprite.value();
}

bool MySprite::hasSprite() const {
    return sprite.has_value();
}

void MySprite::setPosition(float x, float y) {
    if (sprite) {
        sprite->setPosition({x, y});
    }
}

void MySprite::move(float dx, float dy) {
    if (sprite) {
        sprite->move({dx, dy});
    }
}

void MySprite::setTexture(Texture* tex) {
    // Convertimos a SFMLTexture
    SFMLTexture* sfTexture = dynamic_cast<SFMLTexture*>(tex);

    if (sfTexture) {
        texture = tex;
        
        if (sprite) {
            sprite->setTexture(sfTexture->getSFMLTexture());
        } else {
            sprite.emplace(sfTexture->getSFMLTexture());
        }
    }
}

const Texture* MySprite::getTexture() const {
    return texture;
}

void MySprite::setScale(float x, float y) {
    sprite->setScale({x, y});
}

void MySprite::setOrigin(float x, float y) {
    sprite->setOrigin({x, y});
}

void MySprite::setTextureRect(int x, int y, int w, int h) {
    sprite->setTextureRect(sf::IntRect({x, y}, {w, h}));
}

Rect MySprite::getGlobalBounds() {
    if (!sprite) {
        return Rect(0, 0, 0, 0);
    }
    sf::FloatRect bounds = sprite->getGlobalBounds();

    return Rect(bounds.position.x, bounds.position.y, bounds.size.x, bounds.size.y);
}