#pragma once
#include "state.h"
#include "MaszynaStanow.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

class __declspec(dllexport) GameOver : public state {
private:
    sf::RenderWindow& _window;
    MaszynaStanow& _machine;

    sf::Texture _backgroundTexture;
    sf::Sprite _backgroundSprite;

    sf::SoundBuffer _soundBuffer;
    sf::Sound _gameOverSound;

    sf::Clock _timer;

public:
    GameOver(sf::RenderWindow& window, MaszynaStanow& machine);

    void init() override;
    void handleInput() override;
    void update(float dt) override;
    void draw() override;
};

