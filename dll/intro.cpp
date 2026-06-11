#include "Intro.h"
#include "gra.h"
#include <iostream>

Intro::Intro(sf::RenderWindow& window, MaszynaStanow& machine)
    : _window(window), _machine(machine), _aktualnySlajd(0), _indeksLitery(0), _predkoscPisania(0.04f) {
}

void Intro::init() {
    _window.setView(_window.getDefaultView());
    if (!_font.loadFromFile("P:\\projekt\\Projekt\\Projekt\\aerial.ttf")) {
        std::cout << "BLAD: Nie znaleziono czcionki w Intro!" << std::endl;
    }

    _textWyswietlany.setFont(_font);
    _textWyswietlany.setCharacterSize(32);
    _textWyswietlany.setFillColor(sf::Color::White);
    _textWyswietlany.setOutlineColor(sf::Color::Black);
    _textWyswietlany.setOutlineThickness(2.f);
    _textWyswietlany.setPosition(150.f, 850.f); 

    _ciemnyNalot.setSize(sf::Vector2f(1920.f, 1080.f));
    _ciemnyNalot.setFillColor(sf::Color(0, 0, 0, 160)); 
    _slajdy = {
        {
            "P:\\projekt\\Projekt\\Projekt\\kamurocho.jpg",
            "Year 2005\nAfter 10 years in the prison,\nlegendary yakuza member returns to the streets."
        },
        {
            "P:\\projekt\\Projekt\\Projekt\\kamurocho2.jpg",
            "What he finds is his town, Kamurocho\nat the brink of the war"
        },
        {
            "P:\\projekt\\Projekt\\Projekt\\kamurocho3.jpg", 
            "Can he put an end to the bloodshed?"
        }
    };
    if (!muza.openFromFile("P:\\projekt\\Projekt\\Projekt\\music\\Archnemesis.mp3")) {
        std::cout << "BLAD: Nie znaleziono pliku muzycznego intro!" << std::endl;
    }

    muza.setLoop(true);
    muza.setVolume(15.f); 
    muza.play();

    if (!_textureTlo.loadFromFile(_slajdy[_aktualnySlajd].sciezkaTla)) {
        std::cout << "BLAD: Nie znaleziono zdjecia: " << _slajdy[_aktualnySlajd].sciezkaTla << std::endl;
    }
    _spriteTlo.setTexture(_textureTlo);

    _spriteTlo.setScale(
        1920.f / _textureTlo.getSize().x,
        1080.f / _textureTlo.getSize().y
    );

    _buforTekstu = "";
    _zegarLiter.restart();
}

void Intro::handleInput() {
    sf::Event event;
    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) _window.close();

        if (event.type == sf::Event::KeyReleased) {
            if (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Space) {

                if (_indeksLitery < _slajdy[_aktualnySlajd].pelnyTekst.size()) {
                    _indeksLitery = _slajdy[_aktualnySlajd].pelnyTekst.size();
                    _textWyswietlany.setString(_slajdy[_aktualnySlajd].pelnyTekst);
                }
                else {
                    _aktualnySlajd++;

                    if (_aktualnySlajd >= _slajdy.size()) {
                        muza.stop();
                        _machine.addState(std::make_unique<gra>(_window, _machine), true);
                        return;
                    }
                    else {
                        if (!_textureTlo.loadFromFile(_slajdy[_aktualnySlajd].sciezkaTla)) {
                            std::cout << "BLAD: Nie znaleziono zdjecia: " << _slajdy[_aktualnySlajd].sciezkaTla << std::endl;
                        }
                        _spriteTlo.setTexture(_textureTlo);
                        _spriteTlo.setScale(1920.f / _textureTlo.getSize().x, 1080.f / _textureTlo.getSize().y);

                        _buforTekstu = "";
                        _indeksLitery = 0;
                        _zegarLiter.restart();
                    }
                }
            }
        }
    }
}
void Intro::update(float dt) {
    if (_aktualnySlajd >= _slajdy.size()) {
        return;
    }

    if (_indeksLitery < _slajdy[_aktualnySlajd].pelnyTekst.size()) {
        if (_zegarLiter.getElapsedTime().asSeconds() > _predkoscPisania) {
            _buforTekstu += _slajdy[_aktualnySlajd].pelnyTekst[_indeksLitery];
            _textWyswietlany.setString(_buforTekstu);
            _indeksLitery++;
            _zegarLiter.restart();
        }
    }
}

void Intro::draw() {
    _window.setView(_window.getDefaultView());

    _window.draw(_spriteTlo);
    _window.draw(_ciemnyNalot);
    _window.draw(_textWyswietlany);
}
