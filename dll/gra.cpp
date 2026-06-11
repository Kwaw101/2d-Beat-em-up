#include "gra.h"
#include "menu.h"
#include "GameOver.h"
#include "gracz.h"
#include "MiniBoss.h"
#include "Boss.h"
#include <iostream>

gra::gra(sf::RenderWindow& window, MaszynaStanow& machine)
    : _window(window), _machine(machine),
    player("Kiryu", 100.f, "P:\\projekt\\Projekt\\Projekt\\gracz\\kiryu.png", "P:\\projekt\\Projekt\\Projekt\\gracz\\kiryuatak.png") {
}

void gra::init() {
    mapa1.seg("P:\\projekt\\Projekt\\Projekt\\begin.jpg");
    mapa2.seg("P:\\projekt\\Projekt\\Projekt\\background3.jpg");
    mapa2.seg("P:\\projekt\\Projekt\\Projekt\\background2.jpg");
    mapa2.seg("P:\\projekt\\Projekt\\Projekt\\background.jpg");
    mapa3.seg("P:\\projekt\\Projekt\\Projekt\\stage2.jpg");
    mapa4.seg("P:\\projekt\\Projekt\\Projekt\\stage3.jpg");

    float oryginalnaDlugosc = mapa4.getDlugosc();
    if (oryginalnaDlugosc > 0.f) {
        float skalaX = 1920.f / oryginalnaDlugosc;
        mapa4.ustawSkale(skalaX, 1.f);
    }

    ground.setSize(sf::Vector2f(mapa2.getDlugosc(), 500.f));
    ground.setFillColor(sf::Color::Black);
    ground.setPosition(0.f, 1000.f);

    if (!_font.loadFromFile("P:\\projekt\\Projekt\\Projekt\\aerial.ttf")) {
        std::cout << "BLAD: Nie znaleziono pliku czcionki!" << std::endl;
    }
    _komunikat.setFont(_font);
    _komunikat.setCharacterSize(60);
    _komunikat.setFillColor(sf::Color::White);
    _komunikat.setOutlineColor(sf::Color::Black);
    _komunikat.setOutlineThickness(3.f);

    if (!avatarTexture.loadFromFile("P:\\projekt\\Projekt\\Projekt\\gracz\\avatar.png")) {
        std::cout << "BLAD: Nie znaleziono pliku avatar.png!" << std::endl;
    }
    avatarSprite.setTexture(avatarTexture);
    avatarSprite.setPosition(20.f, 20.f);
    avatarSprite.setScale(0.8f, 0.8f);
    hpBarOuter.setSize(sf::Vector2f(400.f, 35.f));
    hpBarOuter.setFillColor(sf::Color(50, 0, 0));
    hpBarOuter.setOutlineColor(sf::Color::Black);
    hpBarOuter.setOutlineThickness(2.f);
    hpBarOuter.setPosition(150.f, 40.f);
    hpBarInner.setSize(sf::Vector2f(400.f, 35.f));
    hpBarInner.setFillColor(sf::Color(200, 0, 0));
    hpBarInner.setPosition(150.f, 40.f);

    enemyHpBarOuter.setSize(sf::Vector2f(400.f, 25.f));
    enemyHpBarOuter.setFillColor(sf::Color(40, 40, 40));
    enemyHpBarOuter.setOutlineColor(sf::Color::Black);
    enemyHpBarOuter.setOutlineThickness(2.f);
    enemyHpBarOuter.setPosition(1400.f, 85.f);
    enemyHpBarInner.setSize(sf::Vector2f(400.f, 25.f));
    enemyHpBarInner.setFillColor(sf::Color(200, 100, 0));
    enemyHpBarInner.setPosition(1400.f, 85.f);
    aktywnieAttakowanyWrog = nullptr;

    _etap = 1;
    player.ustawBariere(mapa1);
    camera.setSize(1920, 1080);

    _pokazPoczatekEtapu = true;
    _komunikat.setString("Before he goes any further,\nhe must prove his strength");
    _komunikat.setPosition(150.f, 100.f);
    _komunikatTimer.restart();

    if (!muza.openFromFile("P:\\projekt\\Projekt\\Projekt\\music\\YOUR KNIFE FEELS GOOD.mp3")) {
        std::cout << "BLAD: Nie znaleziono muzyki dla etapu 1!" << std::endl;
    }
    muza.setLoop(true);
    muza.setVolume(15.f);
    muza.play();

    enemi.push_back(std::make_unique<enemy>(
        "P:\\projekt\\Projekt\\Projekt\\homeless_1/Idle_2.png",
        "P:\\projekt\\Projekt\\Projekt\\homeless_1/Idle_2.png",
        "P:\\projekt\\Projekt\\Projekt\\homeless_1/Idle_2.png",
        "P:\\projekt\\Projekt\\Projekt\\homeless_1/Dead.png", 
        sf::Vector2f(1100.f, 975.f),
        50.f,
        0.0f,
        0.0f,
        10, 10, 10, 4,
        0
    ));
}

void gra::handleInput() {
    sf::Event event;
    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) _window.close();

        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
            muza.stop();
            _machine.addState(std::make_unique<menu>(_window, _machine), true);
        }
    }
    player.handleInput();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::E) && sf::Keyboard::isKeyPressed(sf::Keyboard::Q)) {
        enemi.clear();
        aktywnieAttakowanyWrog = nullptr;

        _etap = 4;
        _wyswietlajKomunikat = false;

        player.setPosition(100.f, 950.f);
        player.ustawBariere(mapa4);

        enemi.push_back(std::make_unique<Boss>(
            "P:\\projekt\\Projekt\\Projekt\\boss.png",
            sf::Vector2f(1600.f, 1025.f),
            500.f, 3.2f, 25.f
        ));

    }
}

void gra::update(float dt) {
    sf::FloatRect przeszkodaDlaGracza(0, 0, 0, 0);

    if (_pokazPoczatekEtapu) {
        if (_komunikatTimer.getElapsedTime().asSeconds() > 3.0f) {
            _pokazPoczatekEtapu = false;
        }
    }

    if (player.getHp() <= 0) {
        _machine.addState(std::make_unique<GameOver>(_window, _machine), true);
        return;
    }

    for (int i = 0; i < enemi.size(); i++) {
        enemy* ptrEnemy = dynamic_cast<enemy*>(enemi[i].get());

        if (ptrEnemy) ptrEnemy->update(player.getPosition());
        else enemi[i]->update();

        Boss* testBoss = dynamic_cast<Boss*>(enemi[i].get());

        if (ptrEnemy) {
            if (ptrEnemy->getIsAttacking() && !ptrEnemy->getHasDealtDamage()) {

                bool czyToMomentUderzenia = false;
                float aktualnyDmgCiosu = ptrEnemy->getDamage();

                if (testBoss) {
                    int klatka = testBoss->getCurrentFrame();

                    if (klatka == 4 || klatka == 8) {
                        czyToMomentUderzenia = true;
                        aktualnyDmgCiosu = 10.f;
                    }
                    else if (klatka == 4 || klatka == 16) {
                        czyToMomentUderzenia = true;
                        aktualnyDmgCiosu = 15.f;
                    }
                }
                else {
                    if (ptrEnemy->getCurrentFrame() == ptrEnemy->getDmgFrame()) {
                        czyToMomentUderzenia = true;
                    }
                }

                if (czyToMomentUderzenia) {
                    bool hit = false;
                    if (testBoss) {
                        hit = testBoss->getHitbox().intersects(player.getBodyBounds());
                    }
                    else {
                        hit = ptrEnemy->getBounds().intersects(player.getBodyBounds());
                    }

                    if (hit) {
                        if (player.getPosition().y >= 940.f) {
                            player.takeDmg(aktualnyDmgCiosu);
                            ptrEnemy->setHasDealtDamage(true);
                        }
                    }
                }
            }
        }

        if (!enemi[i]->isDeadStatus()) {

            bool kolizjaCial = false;
            sf::FloatRect graniceWroga;

            if (testBoss) {
                kolizjaCial = player.getBodyBounds().intersects(testBoss->getBodyBounds());
                graniceWroga = testBoss->getBodyBounds();
            }
            else {
                kolizjaCial = player.getBodyBounds().intersects(enemi[i]->getBounds());
                graniceWroga = enemi[i]->getBounds();
            }

            if (kolizjaCial) {
                if (testBoss && !testBoss->getIsAttacking()) {
                    float pX = player.getPosition().x;
                    float bX = testBoss->getPosition().x;

                    if (pX < bX) {
                        player.setPosition(pX - 5.f, player.getPosition().y);
                        testBoss->setPosition(bX + 5.f, testBoss->getPosition().y);
                    }
                    else {
                        player.setPosition(pX + 5.f, player.getPosition().y);
                        testBoss->setPosition(bX - 5.f, testBoss->getPosition().y);
                    }
                }

                float ruchX = player.getMovement().x;
                float pozycjaGraczaX = player.getPosition().x;
                float pozycjaWrogaX = enemi[i]->getPosition().x;

                if (pozycjaWrogaX > pozycjaGraczaX) {
                    if (ruchX > 0.f) {
                        przeszkodaDlaGracza = graniceWroga;
                    }
                }
                else if (pozycjaWrogaX < pozycjaGraczaX) {
                    if (ruchX < 0.f) {
                        przeszkodaDlaGracza = graniceWroga;
                    }
                }
            }
        }

        if (player.isAttacking() && !player.hasDealtDamage()) {
            if (player.getHitbox().intersects(enemi[i]->getBounds())) {
                enemi[i]->takeDmg(player.AD());
                player.setDamageDealt(true);

                enemy* uderzonyWrog = dynamic_cast<enemy*>(enemi[i].get());
                if (uderzonyWrog) {
                    aktywnieAttakowanyWrog = uderzonyWrog;
                    enemyHpBarTimer.restart();
                }
            }
        }

        if (enemi[i]->getRemoveStatus()) {
            enemi.erase(enemi.begin() + i);
            i--;
            continue;
        }
    }

    player.moveIfPossible(player.getMovement(), przeszkodaDlaGracza);
    player.update();

    float hpProcent = player.getHp() / 100.f;
    if (hpProcent < 0.f) hpProcent = 0.f;
    hpBarInner.setSize(sf::Vector2f(400.f * hpProcent, 35.f));

    if (aktywnieAttakowanyWrog != nullptr) {
        if (aktywnieAttakowanyWrog->isDeadStatus() || enemyHpBarTimer.getElapsedTime().asSeconds() > 4.0f) {
            aktywnieAttakowanyWrog = nullptr;
        }
        else {
            float enemyHpProcent = aktywnieAttakowanyWrog->getHp() / aktywnieAttakowanyWrog->getMaxHp();
            if (enemyHpProcent < 0.f) enemyHpProcent = 0.f;

            enemyHpBarInner.setSize(sf::Vector2f(400.f * enemyHpProcent, 25.f));
        }
    }

    float maxDlugosc = (_etap == 1) ? mapa1.getDlugosc() :
        (_etap == 2) ? mapa2.getDlugosc() :
        (_etap == 3) ? mapa3.getDlugosc() : mapa4.getDlugosc();

    float cameraX = player.getPosition().x;

    if (cameraX < 960.f) cameraX = 960.f;
    if (cameraX > maxDlugosc - 960.f) cameraX = maxDlugosc - 960.f;

    camera.setCenter(cameraX, 540);

    if (enemi.empty() && !_wyswietlajKomunikat) {
        if (_etap == 1) {
            _wyswietlajKomunikat = true;
            _komunikat.setString("Well done, now go get'em tiger");
            _komunikat.setPosition(150.f, 100.f);
            _komunikatTimer.restart();
        }
    }
    if (_etap == 2 && enemi.empty() && !_wyswietlajKomunikat) {
        if (player.getPosition().x >= 5500.f) {
            _wyswietlajKomunikat = true;
            _komunikat.setString("This town never changes...");
            _komunikat.setPosition(250.f, 100.f);
            _komunikatTimer.restart();
        }
    }
    if (enemi.empty() && !_wyswietlajKomunikat) {
        if (_etap == 3) {
            _wyswietlajKomunikat = true;
            _komunikat.setString("It's time to settle this");
            _komunikat.setPosition(150.f, 100.f);
            _komunikatTimer.restart();
        }
    }

    if (_wyswietlajKomunikat && _komunikatTimer.getElapsedTime().asSeconds() > 3.0f) {
        if (_etap == 1) {
            _etap = 2;
            _wyswietlajKomunikat = false;

            player.setPosition(100.f, 950.f);
            player.ustawBariere(mapa2);

            enemi.push_back(std::make_unique<enemy>(
                "P:\\projekt\\Projekt\\Projekt\\homeless_1/Idle_2.png", "P:\\projekt\\Projekt\\Projekt\\homeless_1/Walk.png", "P:\\projekt\\Projekt\\Projekt\\homeless_1/Attack_1.png", "P:\\projekt\\Projekt\\Projekt\\homeless_1/Dead.png",
                sf::Vector2f(1200.f, 975.f), 50.f, 2.5f, 5.f,
                10, 8, 5, 4, 120
            ));
            enemi.push_back(std::make_unique<enemy>(
                "P:\\projekt\\Projekt\\Projekt\\homeless_2/Idle.png", "P:\\projekt\\Projekt\\Projekt\\homeless_2/Walk.png", "P:\\projekt\\Projekt\\Projekt\\homeless_2/Attack_1.png", "P:\\projekt\\Projekt\\Projekt\\homeless_2/Dead.png",
                sf::Vector2f(2000.f, 975.f), 50.f, 2.5f, 5.f,
                7, 8, 10, 7, 150
            ));
            enemi.push_back(std::make_unique<enemy>(
                "P:\\projekt\\Projekt\\Projekt\\City_men_2/Idle.png", "P:\\projekt\\Projekt\\Projekt\\City_men_2/Walk.png", "P:\\projekt\\Projekt\\Projekt\\City_men_2/Attack.png", "P:\\projekt\\Projekt\\Projekt\\City_men_2/Dead.png",
                sf::Vector2f(2800.f, 975.f), 60.f, 2.5f, 6.25f,
                6, 10, 4, 3, 120
            ));
            enemi.push_back(std::make_unique<enemy>(
                "P:\\projekt\\Projekt\\Projekt\\City_men_3/Idle.png", "P:\\projekt\\Projekt\\Projekt\\City_men_3/Walk.png", "P:\\projekt\\Projekt\\Projekt\\City_men_3/Attack.png", "P:\\projekt\\Projekt\\Projekt\\City_men_3/Dead.png",
                sf::Vector2f(3600.f, 975.f), 60.f, 2.5f, 6.25f,
                6, 10, 4, 3, 120
            ));
            enemi.push_back(std::make_unique<enemy>(
                "P:\\projekt\\Projekt\\Projekt\\City_men_1/Idle.png", "P:\\projekt\\Projekt\\Projekt\\City_men_1/Walk.png", "P:\\projekt\\Projekt\\Projekt\\City_men_1/Attack_1.png", "P:\\projekt\\Projekt\\Projekt\\City_men_1/Dead.png",
                sf::Vector2f(4400.f, 975.f), 70.f, 2.5f, 7.5f,
                6, 6, 5, 3, 135
            ));
            enemi.push_back(std::make_unique<enemy>(
                "P:\\projekt\\Projekt\\Projekt\\Raider_3/Idle.png", "P:\\projekt\\Projekt\\Projekt\\Raider_3/Walk.png", "P:\\projekt\\Projekt\\Projekt\\Raider_3/Attack_1.png", "P:\\projekt\\Projekt\\Projekt\\Raider_3/Dead.png",
                sf::Vector2f(5300.f, 975.f), 70.f, 2.5f, 7.5f,
                6, 6, 5, 3, 150
            ));
        }
        else if (_etap == 2) {
            _etap = 3;
            _wyswietlajKomunikat = false;

            player.setPosition(100.f, 950.f);
            player.ustawBariere(mapa3);

            muza.stop();
            if (muza.openFromFile("P:\\projekt\\Projekt\\Projekt\\music\\Fly.mp3")) 
                muza.play();

            enemi.push_back(std::make_unique<MiniBoss>(
                "P:\\projekt\\Projekt\\Projekt\\Gangsters_2\\Idle.png",
                "P:\\projekt\\Projekt\\Projekt\\Gangsters_2\\Walk.png",
                "P:\\projekt\\Projekt\\Projekt\\Gangsters_2\\Attack_1.png",
                "P:\\projekt\\Projekt\\Projekt\\Gangsters_2\\Attack_2.png",
                "P:\\projekt\\Projekt\\Projekt\\Gangsters_2\\Attack_3.png",
                "P:\\projekt\\Projekt\\Projekt\\Gangsters_2\\Dead.png",
                sf::Vector2f(1600.f, 975.f), 150.f, 2.75f, 15.f
            ));
        }
        else if (_etap == 3) {
            _etap = 4;
            _wyswietlajKomunikat = false;
            player.setPosition(100.f, 950.f);
            player.ustawBariere(mapa4);

            muza.stop();
            if (muza.openFromFile("P:\\projekt\\Projekt\\Projekt\\music\\Destiny.mp3")) 
                muza.play();

            enemi.push_back(std::make_unique<Boss>(
                "P:\\projekt\\Projekt\\Projekt\\boss.png",
                sf::Vector2f(1600.f, 1025.f),
                500.f, 3.2f, 25.f
            ));
        }
    }
}

void gra::draw() {
    _window.setView(camera);

    if (_etap == 1) mapa1.draw(_window);
    else if (_etap == 2) mapa2.draw(_window);
    else if (_etap == 3) mapa3.draw(_window);
    else if (_etap == 4) mapa4.draw(_window);

    _window.draw(ground);

    for (auto& wrog : enemi) wrog->draw(_window);
    player.draw(_window);

    _window.setView(_window.getDefaultView());

    _window.draw(hpBarOuter);
    _window.draw(hpBarInner);
    _window.draw(avatarSprite);

    if (aktywnieAttakowanyWrog != nullptr) {
        _window.draw(enemyHpBarOuter);
        _window.draw(enemyHpBarInner);
    }


    if (_wyswietlajKomunikat || _pokazPoczatekEtapu) {
        _window.setView(_window.getDefaultView());
        _window.draw(_komunikat);
    }
}