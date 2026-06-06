#include "enemy.h"
#include <cmath>

enemy::enemy(std::string pathIdle, std::string pathWalk, std::string pathAttack, std::string pathDead,
    sf::Vector2f pos, float hpIn, float speedIn, float dmgIn,
    int maxIdle, int maxWalk, int maxAttack, int dmgFrame, int atkRange)
    : bezdomny(pathIdle, pos)
{
    textureWalk.loadFromFile(pathWalk);
    textureAttack.loadFromFile(pathAttack);
    textureDead.loadFromFile(pathDead);

    this->hp = hpIn;
    this->maxHp = hpIn;
    this->moveSpeed = speedIn;
    this->damage = dmgIn;

    this->_maxIdleFrames = maxIdle;
    this->_maxWalkFrames = maxWalk;
    this->_maxAttackFrames = maxAttack;
    this->_dmgFrame = dmgFrame;
    this->attackRange = atkRange;

    this->detectionRange = 600.f;
    this->cooldownTime = 1.5f;

    this->isAttacking = false;
    this->hasDealtDamage = false;

    sprite.setScale(-3.5f, 3.5f);
}

void enemy::update(const sf::Vector2f& playerPos) {
    if (isDead) {
        if (deadFrame < 5) {
            if (deathAnimClock.getElapsedTime().asSeconds() > 0.12f) {
                deadFrame++;
                ramka.left = deadFrame * 128;
                sprite.setTextureRect(ramka);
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
    }

    else if (absDistance <= attackRange) {
        if (attackCooldown.getElapsedTime().asSeconds() > cooldownTime) {
            isAttacking = true;
            currentFrame = 0;
            hasDealtDamage = false;
        }
    }
    else if (absDistance < detectionRange) {
        float direction = (distance > 0) ? 1.f : -1.f;
        sprite.move(direction * moveSpeed, 0.f);

        sprite.setScale(direction * 3.5f, 3.5f);

        animateWalk();
    }
    else {
        animateIdle();
    }

    if (red && hurtClock.getElapsedTime().asSeconds() > 0.1f) {
        sprite.setColor(sf::Color::White);
        red = false;
    }
}

void enemy::animateWalk() {
    if (animClock.getElapsedTime().asSeconds() > 0.1f) {
        currentFrame = (currentFrame + 1) % _maxWalkFrames;
        ramka.left = currentFrame * 128;
        sprite.setTexture(textureWalk);
        sprite.setTextureRect(ramka);
        animClock.restart();
    }
}

void enemy::animateAttack() {
    if (animClock.getElapsedTime().asSeconds() > 0.08f) {
        currentFrame++;
        if (currentFrame >= _maxAttackFrames) {
            isAttacking = false;
            currentFrame = 0;
            attackCooldown.restart();
        }
        ramka.left = currentFrame * 128;
        sprite.setTexture(textureAttack);
        sprite.setTextureRect(ramka);
        animClock.restart();
    }
}

void enemy::animateIdle() {
    if (animClock.getElapsedTime().asSeconds() > 0.2f) {
        currentFrame = (currentFrame + 1) % _maxIdleFrames;
        ramka.left = currentFrame * 128;
        sprite.setTexture(texture);
        sprite.setTextureRect(ramka);
        animClock.restart();
    }
}

float enemy::getHp() const { return hp; }
float enemy::getMaxHp() const { return maxHp; }
