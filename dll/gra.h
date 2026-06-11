#pragma once
#include "state.h"
#include "gracz.h"
#include "tlo.h"
#include "enemy.h"
#include "MaszynaStanow.h"
#include <vector>
#include <memory>
#include <SFML/Audio.hpp>

class __declspec(dllexport) gra : public state {
private:
    sf::RenderWindow& _window;
    MaszynaStanow& _machine;

    gracz player;
    tlo mapa1, mapa2, mapa3, mapa4;
    sf::RectangleShape ground;
    sf::View camera;
    std::vector<std::unique_ptr<bezdomny>> enemi;

    sf::Font _font;
    int _etap = 1;
    sf::Text _komunikat;
    sf::Clock _komunikatTimer;
    sf::Music muza;

    bool _wyswietlajKomunikat = false;
    bool _pokazPoczatekEtapu = false;

    sf::Texture avatarTexture;
    sf::Sprite avatarSprite;
    sf::RectangleShape hpBarOuter;
    sf::RectangleShape hpBarInner;

    sf::RectangleShape enemyHpBarOuter;
    sf::RectangleShape enemyHpBarInner;
    enemy* aktywnieAttakowanyWrog = nullptr;
    sf::Clock enemyHpBarTimer;

public:
    gra(sf::RenderWindow& window, MaszynaStanow& machine);

    void init() override;
    void handleInput() override;
    void update(float dt) override;
    void draw() override;
};