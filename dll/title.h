#pragma once
#include "state.h"
#include "MaszynaStanow.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

class __declspec(dllexport) Title : public state {
private:
    sf::RenderWindow& _window;
    MaszynaStanow& _machine;

    sf::Texture _texture;
    sf::Sprite _sprite;
    sf::Music muza;

    sf::Font _font;
    sf::Text _text;
    sf::Clock _blinkClock;
    bool _showText = true;

public:
    Title(sf::RenderWindow& window, MaszynaStanow& machine);

    void init() override;
    void handleInput() override;
    void update(float dt) override;
    void draw() override;
};
