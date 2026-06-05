#include "GameOver.h"
#include "menu.h"
#include <iostream>

GameOver::GameOver(sf::RenderWindow& window, MaszynaStanow& machine)
    : _window(window), _machine(machine) {
}

void GameOver::init() {
    if (!_backgroundTexture.loadFromFile("P:\\projekt\\Projekt\\Projekt\\game over.jpg")) {
        std::cout << "BLAD: Nie znaleziono game over.png" << std::endl;
    }
    _backgroundSprite.setTexture(_backgroundTexture);

    float scaleX = 1920.f / _backgroundTexture.getSize().x;
    float scaleY = 1080.f / _backgroundTexture.getSize().y;
    _backgroundSprite.setScale(scaleX, scaleY);

    if (!_soundBuffer.loadFromFile("P:\\projekt\\Projekt\\Projekt\\music\\game_over.mp3")) {
        std::cout << "BLAD: Nie znaleziono pliku gameover.mp3" << std::endl;
    }
    _gameOverSound.setBuffer(_soundBuffer);
    _gameOverSound.setVolume(50.f);
    _gameOverSound.play();

    _timer.restart();
}

void GameOver::handleInput() {
    sf::Event event;
    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            _window.close();
        }
    }
}

void GameOver::update(float dt) {
    if (_timer.getElapsedTime().asSeconds() > 5.0f) {
        _gameOverSound.stop();

        _machine.addState(std::make_unique<menu>(_window, _machine), true);
    }
}

void GameOver::draw() {
    _window.setView(_window.getDefaultView());
    _window.draw(_backgroundSprite);
}