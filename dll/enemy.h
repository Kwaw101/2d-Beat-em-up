#pragma once
#include "bezdomny.h"
#include <string>
#include <SFML/Graphics.hpp>

class __declspec(dllexport) enemy : public bezdomny {
protected:
    sf::Texture textureWalk;
    sf::Texture textureAttack;

    float moveSpeed;
    float attackRange;
    float detectionRange;
    float damage;
    float maxHp;

    bool isAttacking;
    sf::Clock attackCooldown;
    float cooldownTime;

    bool hasDealtDamage;

    int _maxWalkFrames;
    int _maxAttackFrames;
    int _maxIdleFrames;
    int _dmgFrame;

public:
    enemy(std::string pathIdle, std::string pathWalk, std::string pathAttack, std::string pathDead,
        sf::Vector2f pos, float hpIn, float speedIn, float dmgIn,
        int maxIdle, int maxWalk, int maxAttack, int dmgFrame, int atkRange);

    virtual void update(const sf::Vector2f& playerPos);
    bool getIsAttacking() const { return isAttacking; }
    int getCurrentFrame() const { return currentFrame; }
    float getDamage() const { return damage; }
    bool getHasDealtDamage() const { return hasDealtDamage; }
    void setHasDealtDamage(bool val) { hasDealtDamage = val; }
    int getDmgFrame() const { return _dmgFrame; }
    float getHp() const;
    float getMaxHp() const;

protected:
    virtual void animateWalk();
    virtual void animateAttack();
    virtual void animateIdle();
};
