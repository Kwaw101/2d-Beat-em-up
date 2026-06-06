#include "MiniBoss.h"

MiniBoss::MiniBoss(std::string pathIdle, std::string pathWalk,
    std::string pathAtk1, std::string pathAtk2, std::string pathAtk3,
    std::string pathDead, sf::Vector2f pos, float hpIn, float speedIn, float dmgIn)
    : enemy(pathIdle, pathWalk, pathAtk1, pathDead, pos, hpIn, speedIn, dmgIn, 6, 8, 6, 3, 160)
{
    textureAttack1.loadFromFile(pathAtk1);
    textureAttack2.loadFromFile(pathAtk2);
    textureAttack3.loadFromFile(pathAtk3);

    comboStep = 1;
}

void MiniBoss::update(const sf::Vector2f& playerPos) {
    enemy::update(playerPos);
}

void MiniBoss::animateAttack() {
    if (animClock.getElapsedTime().asSeconds() > 0.09f) {
        currentFrame++;

        int currentMaxFrames = _maxAttackFrames;

        if (currentFrame >= currentMaxFrames) {
            currentFrame = 0;
            hasDealtDamage = false;

            if (comboStep == 1) {
                comboStep = 2;
                _maxAttackFrames = 4;
                _dmgFrame = 1;
                sprite.setTexture(textureAttack2);
            }
            else if (comboStep == 2) {
                comboStep = 3;
                _maxAttackFrames = 6;
                _dmgFrame = 4;
                sprite.setTexture(textureAttack3);
            }
            else if (comboStep == 3) {
                isAttacking = false;
                comboStep = 1;
                _maxAttackFrames = 6;
                _dmgFrame = 3;
                attackCooldown.restart();
            }
        }

        ramka.left = currentFrame * 128;

        if (comboStep == 1) sprite.setTexture(textureAttack1);
        else if (comboStep == 2) sprite.setTexture(textureAttack2);
        else if (comboStep == 3) sprite.setTexture(textureAttack3);

        sprite.setTextureRect(ramka);
        animClock.restart();
    }
}