#pragma once
#include "state.h"
#include "MaszynaStanow.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <SFML/Audio.hpp>

struct SlajdIntro {
    std::string sciezkaTla;
    std::string pelnyTekst;
};

class __declspec(dllexport) Intro : public state {
private:
    sf::RenderWindow& _window;
    MaszynaStanow& _machine;

    std::vector<SlajdIntro> _slajdy;
    size_t _aktualnySlajd;

    sf::Music muza;
    sf::Texture _textureTlo;
    sf::Sprite _spriteTlo;
    sf::Font _font;
    sf::Text _textWyswietlany;
    sf::RectangleShape _ciemnyNalot;

    std::string _buforTekstu;
    size_t _indeksLitery;
    sf::Clock _zegarLiter;
    float _predkoscPisania;

public:
    Intro(sf::RenderWindow& window, MaszynaStanow& machine);

    void init() override;
    void handleInput() override;
    void update(float dt) override;
    void draw() override;
};