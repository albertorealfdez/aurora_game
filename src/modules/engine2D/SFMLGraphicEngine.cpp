#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Graphics.hpp>

#include "SFMLGraphicEngine.h"
#include "MySprite.h"

SFMLGraphicEngine::SFMLGraphicEngine() {
    window = new sf::RenderWindow(sf::VideoMode({1280u, 720u}), "Aurora Game");
}

SFMLGraphicEngine::~SFMLGraphicEngine() {
    if (window->isOpen()) {
        window->close();
    }

    delete window;
}

static Key fromSFMLKey(sf::Keyboard::Key sfKey) {
    Key key;

    switch (sfKey)
    {
        case sf::Keyboard::Key::Escape:
            key = Key::Escape;
            break;
        case sf::Keyboard::Key::W:
            key = Key::W;
            break;
        case sf::Keyboard::Key::A:
            key = Key::A;
            break;
        case sf::Keyboard::Key::S:
            key = Key::S;
            break;
        case sf::Keyboard::Key::D:
            key = Key::D;
            break;
        

        case sf::Keyboard::Key::Space:
            key = Key::Space;
            break;

        default:
            key = Key::Unknown;
            break;
    }
    return key;
}

bool SFMLGraphicEngine::isOpen() {
    return window->isOpen();
}

bool SFMLGraphicEngine::pollEvent(Event& event) {
    const std::optional sfEvent = window->pollEvent();

    if (sfEvent) {
        if (sfEvent->is<sf::Event::Closed>()) {
            event.type = EventType::Closed;
            return true;
        }
        else if (const auto* keyPressed = sfEvent->getIf<sf::Event::KeyPressed>()) {
            event.type = EventType::KeyPressed;
            event.key = fromSFMLKey(keyPressed->code);
            return true;
        }
        else if (const auto* keyReleased = sfEvent->getIf<sf::Event::KeyReleased>()) {
            event.type = EventType::KeyReleased;
            event.key = fromSFMLKey(keyReleased->code);
            return true;
        }
        else {
            event.type = EventType::None;
            event.key = Key::Unknown;
            return true;
        }
    }
    return false;
}


void SFMLGraphicEngine::clear() {
    while (const std::optional event = window->pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window->close();
        }
    }
    window->clear(sf::Color::Black);
}

void SFMLGraphicEngine::display() {
    window->display();
}

void SFMLGraphicEngine::setCamera(Camera& camera) {
    sf::Vector2f position = {camera.getPosition().x, camera.getPosition().y};
    sf::Vector2f size = { 
        camera.getSize().x * camera.getZoom(),
        camera.getSize().y * camera.getZoom()
    };

    view.setCenter(position);
    view.setSize(size);
    window->setView(view);
}

void SFMLGraphicEngine::drawText(const MyText& myText) {
    window->setView(window->getDefaultView());
    window->draw(myText.getSFMLText());
    window->setView(view);
}

void SFMLGraphicEngine::drawSprite(const MySprite& mySprite) {
    window->draw(mySprite.getSFMLSprite());
}

void SFMLGraphicEngine::drawDebugRect(const Rect& rect) {
    sf::RectangleShape shape;
    unsigned char r = 0;
    unsigned char g = 255;
    unsigned char b = 0;

    shape.setPosition({rect.x, rect.y});
    shape.setSize({rect.width, rect.height});
    shape.setFillColor(sf::Color(r, g, b, 60));
    shape.setOutlineColor(sf::Color(r, g, b, 255));
    shape.setOutlineThickness(1.5f);

    window->draw(shape);
}