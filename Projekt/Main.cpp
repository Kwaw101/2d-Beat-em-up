
#include <SFML/Graphics.hpp>
#include <SFML/Audio/Music.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include "MaszynaStanow.h"
#include "state.h"
#include "gracz.h"
#include "tlo.h"
#include "bezdomny.h"
#include "enemy.h"
#include "menu.h"
#include "Title.h"
#include <iostream>
#include <vector>

int main()
{
    // 1. Inicjalizacja okna
    sf::RenderWindow window(sf::VideoMode(1920, 1080), "Moja gierka"); //sf::Style::Fullscreen
    window.setFramerateLimit(60);

    // 2. Inicjalizacja Maszyny Stanów
    MaszynaStanow machine;
    sf::Clock clock;

    // 3. Dodanie stanu pocz¹tkowego
    machine.addState(std::make_unique<menu>(window, machine));
    machine.addState(std::make_unique<Title>(window, machine));

    // 4. G³ówna pêtla
    while (window.isOpen()) {
        machine.processStateChanges();

        float dt = clock.restart().asSeconds();

        auto& activeState = machine.getActiveState();

        activeState->handleInput();
        activeState->update(dt);

        window.clear();
        activeState->draw();
        window.display();
    }

    return 0;
}