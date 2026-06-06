#pragma once
#include "enemy.h"

class __declspec(dllexport) MiniBoss : public enemy {
private:
    sf::Texture textureAttack1;
    sf::Texture textureAttack2;
    sf::Texture textureAttack3;

    int comboStep;

public:
    MiniBoss(std::string pathIdle, std::string pathWalk,
        std::string pathAtk1, std::string pathAtk2, std::string pathAtk3,
        std::string pathDead, sf::Vector2f pos, float hpIn, float speedIn, float dmgIn);

    void update(const sf::Vector2f& playerPos) override;
    void animateAttack() override;
};

