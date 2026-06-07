#pragma once
#include "enemy.h"

class Boss : public enemy {
private:
    sf::Texture textureProjectileAttack;
    sf::Clock rangedAttackCooldown;
    float rangedCooldownTime;

    bool isCastingRanged;
    int maxRangedFrames;

public:
    Boss(std::string pathIdle, std::string pathWalk, std::string pathMelee,
        std::string pathRanged, std::string pathDead, sf::Vector2f pos,
        float hpIn, float speedIn, float dmgIn);

    void update(const sf::Vector2f& playerPos) override;
    void animateAttack() override;

    bool getIsCastingRanged() const { return isCastingRanged; }
};

