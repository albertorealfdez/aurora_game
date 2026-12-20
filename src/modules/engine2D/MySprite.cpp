#include <iostream>
#include "MySprite.h"
#include "SFMLTexture.h"

const sf::Texture& MySprite::extractSFMLTexture(Texture* tex) {
    if (!tex) {
        throw std::invalid_argument("MySprite recibió una Texture* nullptr");
    }
    SFMLTexture* sfTexture = dynamic_cast<SFMLTexture*>(tex);
    if (!sfTexture) {
        throw std::invalid_argument("MySprite requiere una SFMLTexture válida");
    }
    return sfTexture->getSFMLTexture();
}

MySprite::MySprite(Texture* tex): sprite(extractSFMLTexture(tex)), texture(tex) {
}

const sf::Sprite& MySprite::getSFMLSprite() const {
    return sprite;
}

void MySprite::setPosition(float x, float y) {
    sprite.setPosition({x, y});
}

void MySprite::move(float dx, float dy) {
    sprite.move({dx, dy});
}

void MySprite::setTexture(Texture* tex) {
    // Convertimos a SFMLTexture
    SFMLTexture* sfTexture = dynamic_cast<SFMLTexture*>(tex);

    if (sfTexture) {
        texture = tex;
        sprite.setTexture(sfTexture->getSFMLTexture());
    }
}

const Texture* MySprite::getTexture() const {
    return texture;
}

void MySprite::setScale(float x, float y) {
    sprite.setScale({x, y});
}

void MySprite::setOrigin(float x, float y) {
    sprite.setOrigin({x, y});
}

void MySprite::setTextureRect(int x, int y, int w, int h) {
    sprite.setTextureRect(sf::IntRect({x, y}, {w, h}));
}

Rect MySprite::getGlobalBounds() {
    sf::FloatRect bounds = sprite.getGlobalBounds();
    return Rect(bounds.position.x, bounds.position.y, bounds.size.x, bounds.size.y);
}