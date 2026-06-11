#pragma once
#include "enemy.h"
#include <vector>

struct KlatkaAnimacji {
    int x;
    int y;
    int width;
    int height;
};

class __declspec(dllexport) Boss : public enemy {
private:
    sf::Clock rangedAttackCooldown;
    float rangedCooldownTime;

    bool isCastingRanged;
    int comboStep;

    std::vector<KlatkaAnimacji> framesIdle;
    std::vector<KlatkaAnimacji> framesWalk;
    std::vector<KlatkaAnimacji> framesMelee;
    std::vector<KlatkaAnimacji> framesRanged;
    std::vector<KlatkaAnimacji> framesDead;

public:
    Boss(std::string pathWholeSheet, sf::Vector2f pos, float hpIn, float speedIn, float dmgIn);

    void update(const sf::Vector2f& playerPos) override;
    void animateIdle() override;
    void animateWalk() override;
    void animateAttack() override;

    bool getIsCastingRanged() const { return isCastingRanged; }
    void setPosition(float x, float y) {
        sprite.setPosition(x, y);
    }

    sf::FloatRect getBounds() const {
        return sprite.getGlobalBounds();
    }

    sf::FloatRect getBodyBounds() const {
        sf::Vector2f pos = sprite.getPosition();
        return sf::FloatRect(pos.x - 35.f, pos.y - 280.f, 70.f, 280.f);
    }
    sf::FloatRect getHitbox() const {
        sf::Vector2f pos = sprite.getPosition();
        float kierunek = (sprite.getScale().x > 0) ? 1.f : -1.f;

        if (kierunek < 0) {
            return sf::FloatRect(pos.x - 180.f, pos.y - 140.f, 160.f, 80.f);
        }
        else {
            return sf::FloatRect(pos.x + 20.f, pos.y - 140.f, 160.f, 80.f);
        }
    }
};