#include "Boss.h"

Boss::Boss(std::string pathIdle, std::string pathWalk, std::string pathMelee,
    std::string pathRanged, std::string pathDead, sf::Vector2f pos,
    float hpIn, float speedIn, float dmgIn)
    : enemy(pathIdle, pathWalk, pathMelee, pathDead, pos, hpIn, speedIn, dmgIn, 6, 8, 6, 3, 150)
{
    textureProjectileAttack.loadFromFile(pathRanged);

    isCastingRanged = false;
    maxRangedFrames = 7;
    rangedCooldownTime = 3.0f;
}

void Boss::update(const sf::Vector2f& playerPos) {
    if (isDead) {
        enemy::update(playerPos);
        return;
    }

    float distance = playerPos.x - sprite.getPosition().x;
    float absDistance = std::abs(distance);

    if (isAttacking) {
        animateAttack();
        return;
    }

    if (absDistance <= attackRange) {
        if (attackCooldown.getElapsedTime().asSeconds() > cooldownTime) {
            isAttacking = true;
            isCastingRanged = false;
            currentFrame = 0;
            hasDealtDamage = false;
        }
    }
    else if (absDistance > attackRange && absDistance <= 600.f) {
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
            sprite.setScale(direction * 3.5f, 3.5f);
            animateWalk();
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

void Boss::animateAttack() {
    if (animClock.getElapsedTime().asSeconds() > 0.1f) {
        currentFrame++;

        int maxFrames = isCastingRanged ? maxRangedFrames : _maxAttackFrames;

        if (currentFrame >= maxFrames) {
            isAttacking = false;
            isCastingRanged = false;
            currentFrame = 0;
            attackCooldown.restart();
            return;
        }

        ramka.left = currentFrame * 128;

        if (isCastingRanged) {
            sprite.setTexture(textureProjectileAttack);
        }
        else {
            sprite.setTexture(textureAttack);
        }

        sprite.setTextureRect(ramka);
        animClock.restart();
    }
}