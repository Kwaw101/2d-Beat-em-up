#include "Boss.h"
#include <cmath>
#include <iostream>

Boss::Boss(std::string pathWholeSheet, sf::Vector2f pos, float hpIn, float speedIn, float dmgIn)
    : enemy(pathWholeSheet, pathWholeSheet, pathWholeSheet, pathWholeSheet,
        pos, hpIn, speedIn, dmgIn, 6, 8, 6, 3, 240)
{
    isCastingRanged = false;
    comboStep = 1;
    rangedCooldownTime = 3.0f;

    framesIdle = {
        { 0,   25, 90,  150 },
        { 90,  25, 80,  150 },
        { 170, 25, 80,  150 },
        { 250, 25, 80,  150 },
        { 330, 25, 80,  150 },
        { 410, 25, 80,  150 }
    };

    framesWalk = {
        { 870,  25, 90,  150 },
        { 960,  25, 110,  150 },
        { 1070,  25, 80,  150 },
        { 1150,  25, 95,  150 }
    };

    framesMelee = {
        { 0,    2525, 75,  170 },
        { 75,   2525, 85,  170 },
        { 160,  2525, 120, 170 },
        { 280,  2525, 90, 170 },
        { 370,  2525, 155, 170 },
        { 525,  2525, 95, 170 },
        { 620,  2525, 145, 170 },
        { 765,  2525, 100,  170 },
        { 865,  2525, 90,  170 },
        { 955,  2525, 75,  170 },
        { 1030, 2525, 130, 170 },
        { 1160, 2525, 85,  170 },
        { 1245, 2525, 85,  170 },
        { 1330, 2525, 85,  170 },
        { 1415, 2525, 105,  170 },
        { 1520, 2525, 95, 170 },
        { 1615, 2525, 140,  170 },
        { 1765, 2525, 85,  170 }
    };

    framesRanged = {
        { 0,     2305, 120, 175 },
        { 120,   2305, 160, 175 },
        { 280,   2305, 115, 175 },
        { 395,   2305, 160, 175 },
        { 555,   2305, 110, 175 },
        { 665,   2305, 165, 175 },
        { 820,   2305, 115, 175 },
        { 935,   2305, 160, 175 },
        { 1095,  2305, 110, 175 },
        { 1205,  2305, 160, 175 },
        { 1365,  2305, 110, 175 },
        { 1475,  2305, 140, 175 },
        { 1605,  2305, 115, 175 },
        { 1720,  2305, 130, 175 },
        { 1850,  2305, 105, 175 },
        { 1960,  2305, 100, 175 }
    };

    framesDead = {
        { 380, 1480, 105, 170 },
        { 490, 1520, 160, 120 },
        { 650, 1520, 150, 120 },
        { 800, 1520, 155, 120 },
        { 955, 1520, 175, 120 }
    };

    sf::Image loaderImage;
    if (loaderImage.loadFromFile(pathWholeSheet)) {
        for (unsigned int y = 0; y < loaderImage.getSize().y; ++y) {
            for (unsigned int x = 0; x < loaderImage.getSize().x; ++x) {
                sf::Color pixelColor = loaderImage.getPixel(x, y);

                if (pixelColor.r > 150 && pixelColor.b > 150 && pixelColor.g < 160) {
                    loaderImage.setPixel(x, y, sf::Color(0, 0, 0, 0));
                }
            }
        }

        texture.loadFromImage(loaderImage);
        textureWalk.loadFromImage(loaderImage);
        textureAttack.loadFromImage(loaderImage);
        textureDead.loadFromImage(loaderImage);

        sprite.setTexture(texture);

        ramka.left = framesIdle[0].x;
        ramka.top = framesIdle[0].y;
        ramka.width = framesIdle[0].width;
        ramka.height = framesIdle[0].height;

        sprite.setTextureRect(ramka);

        sprite.setOrigin(ramka.width / 2.f, ramka.height);
        sprite.setScale(-2.f, 2.f);
    }
}

void Boss::update(const sf::Vector2f& playerPos) {
    if (isDead) {
        if (deadFrame < framesDead.size()) {
            if (deathAnimClock.getElapsedTime().asSeconds() > 0.15f) {

                ramka.left = framesDead[deadFrame].x;
                ramka.top = framesDead[deadFrame].y;
                ramka.width = framesDead[deadFrame].width;
                ramka.height = framesDead[deadFrame].height;

                sprite.setTextureRect(ramka);
                sprite.setOrigin(ramka.width / 2.f, ramka.height);

                deadFrame++;
                deathAnimClock.restart();
            }
        }
        else {
            if (deathAnimClock.getElapsedTime().asSeconds() > 3.0f) {
                remove = true;
            }
        }
        return;
    }

    float distance = playerPos.x - sprite.getPosition().x;
    float absDistance = std::abs(distance);

    if (isAttacking) {
        animateAttack();
        return;
    }

    if (absDistance <= 190.f) {
        if (attackCooldown.getElapsedTime().asSeconds() > cooldownTime) {
            isAttacking = true;
            isCastingRanged = false;
            currentFrame = 0;
            hasDealtDamage = false;
        }
    }
    else if (absDistance > 190.f && absDistance <= 600.f) {
        if (rangedAttackCooldown.getElapsedTime().asSeconds() > rangedCooldownTime) {
            isAttacking = true;
            isCastingRanged = true;
            currentFrame = 0;
            hasDealtDamage = false;
            rangedAttackCooldown.restart();
        }
        else {
            float direction = (distance > 0) ? 1.f : -1.f;
            sprite.move(direction * moveSpeed, 0.f);
            sprite.setScale(direction * 2.f, 2.f);
            animateWalk();
        }
    }
    else if (absDistance < detectionRange) {
        float direction = (distance > 0) ? 1.f : -1.f;
        sprite.move(direction * moveSpeed, 0.f);
        sprite.setScale(direction * 2.f, 2.f);
        animateWalk();
    }
    else {
        float direction = (distance > 0) ? 1.f : -1.f;
        sprite.setScale(direction * 2.f, 2.f);
        animateIdle();
    }

    if (red && hurtClock.getElapsedTime().asSeconds() > 0.1f) {
        sprite.setColor(sf::Color::White);
        red = false;
    }
}

void Boss::animateIdle() {
    _maxIdleFrames = framesIdle.size();
    if (animClock.getElapsedTime().asSeconds() > 0.15f) {
        currentFrame = (currentFrame + 1) % _maxIdleFrames;

        ramka.left = framesIdle[currentFrame].x;
        ramka.top = framesIdle[currentFrame].y;
        ramka.width = framesIdle[currentFrame].width;
        ramka.height = framesIdle[currentFrame].height;

        sprite.setTextureRect(ramka);
        sprite.setOrigin(ramka.width / 2.f, ramka.height);
        animClock.restart();
    }
}

void Boss::animateWalk() {
    _maxWalkFrames = framesWalk.size();

    if (animClock.getElapsedTime().asSeconds() > 0.1f) {
        currentFrame = (currentFrame + 1) % _maxWalkFrames;

        ramka.left = framesWalk[currentFrame].x;
        ramka.top = framesWalk[currentFrame].y;
        ramka.width = framesWalk[currentFrame].width;
        ramka.height = framesWalk[currentFrame].height;

        sprite.setTextureRect(ramka);
        sprite.setOrigin(ramka.width / 2.f, ramka.height);
        animClock.restart();
    }
}

void Boss::animateAttack() {
    if (animClock.getElapsedTime().asSeconds() > 0.125f) {
        currentFrame++;

        int maxFrames = isCastingRanged ? framesRanged.size() : framesMelee.size();

        if (currentFrame >= maxFrames) {
            isAttacking = false;
            isCastingRanged = false;
            currentFrame = 0;
            attackCooldown.restart();
            return;
        }

        if (!isCastingRanged) {
            if (currentFrame == 4 || currentFrame == 8 || currentFrame == 12 || currentFrame == 16) {
                hasDealtDamage = false;
            }
        }

        if (isCastingRanged) {
            ramka.left = framesRanged[currentFrame].x;
            ramka.top = framesRanged[currentFrame].y;
            ramka.width = framesRanged[currentFrame].width;
            ramka.height = framesRanged[currentFrame].height;
        }
        else {
            ramka.left = framesMelee[currentFrame].x;
            ramka.top = framesMelee[currentFrame].y;
            ramka.width = framesMelee[currentFrame].width;
            ramka.height = framesMelee[currentFrame].height;
        }

        sprite.setTextureRect(ramka);
        sprite.setOrigin(ramka.width / 2.f, ramka.height);
        animClock.restart();
    }
}