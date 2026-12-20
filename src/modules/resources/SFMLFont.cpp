#include "SFMLFont.h"

bool SFMLFont::loadFromFile(const string& path) {
    return font.openFromFile(path);
}

const sf::Font& SFMLFont::getSFMLFont() const {
    return font;
}