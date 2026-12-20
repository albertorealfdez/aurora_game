#include "MyText.h"
#include "SFMLFont.h"

#include <iostream>

const sf::Font& MyText::extractSFMLFont(Font* baseFont) {
    SFMLFont* sfFont = dynamic_cast<SFMLFont*>(baseFont);
    if (!sfFont) {
        throw std::invalid_argument("MyText requiere una SFMLFont válida");
    }
    return sfFont->getSFMLFont();
}

MyText::MyText(Font* baseFont, const std::string& content, int px)
    : text(content),
      size(px),
      position({0.f, 0.f}),
      font(baseFont),
      sfText(extractSFMLFont(baseFont), content, static_cast<unsigned int>(px)) {
    sfText.setFillColor(sf::Color::White);
}

void MyText::setText(const string& content) {
    text = content;
    sfText.setString(text);
}

const string& MyText::getText() const {
    return text;
}

void MyText::setSize(int px) {
    size = px;
    sfText.setCharacterSize(size);

}

int MyText::getSize() const {
    return size;
}

void MyText::setPosition(float x, float y) {
    position = {x, y};
    sfText.setPosition({x, y});
}

Vector2 MyText::getPosition() const {
    return position;
}

void MyText::setFont(Font* baseFont) {
    font = baseFont;

    SFMLFont* sfFont = dynamic_cast<SFMLFont*>(font);
    
    if (sfFont) {
        sfText.setFont(sfFont->getSFMLFont());
        sfText.setFillColor(sf::Color::White);
    }
}

Font* MyText::getFont() const {
    return font;
}

const sf::Text& MyText::getSFMLText() const {
    return sfText;
}