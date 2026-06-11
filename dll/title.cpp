#include "title.h"
#include "Menu.h"
#include <SFML/Audio.hpp>
#include <iostream>

Title::Title(sf::RenderWindow& window, MaszynaStanow& machine)
    : _window(window), _machine(machine) {
}

void Title::init() {
    if (!_texture.loadFromFile("P:\\projekt\\Projekt\\Projekt\\intro.jpg")) {
        std::cout << "BLAD: Nie znaleziono grafiki ekranu tytulowego!" << std::endl;
    }
    _sprite.setTexture(_texture);

    _sprite.setScale(1920.f / _texture.getSize().x, 1080.f / _texture.getSize().y);

    if (!muza.openFromFile("P:\\projekt\\Projekt\\Projekt\\music\\With_Vengeance.mp3")) {
        std::cout << "BLAD: Nie znaleziono pliku muzyki menu!" << std::endl;
    }

    muza.setLoop(true);
    muza.setVolume(25.f);

    muza.play();
}

void Title::handleInput() {
    sf::Event event;
    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            _window.close();
        }

        // ZMIANA: Z KeyPressed na KeyReleased!
        if (event.type == sf::Event::KeyReleased) {
            // Bezpieczne przejœcie z Title do Menu po puszczeniu dowolnego klawisza
            muza.stop(); // Stop muzyki Title

            sf::Event czyszczenieBufora;
            while (_window.pollEvent(czyszczenieBufora)) {}

            _machine.addState(std::make_unique<menu>(_window, _machine), true);
        }
    }
}

void Title::update(float dt) {
    if (_blinkClock.getElapsedTime().asSeconds() > 0.5f) {
        _showText = !_showText;
        _blinkClock.restart();
    }
}

void Title::draw() {
    _window.setView(_window.getDefaultView());
    _window.draw(_sprite);
}
