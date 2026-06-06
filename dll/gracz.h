#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "tlo.h"
enum class Stan { IDLE, BIEG, SKOK, ATAK_1, ATAK_2, ATAK_3, KUCANIE };
class __declspec(dllexport) gracz
{
private:
	float speed = 5.f;
	float maxHp;
	float Hp;
	std::string name;
	sf::Sprite sprite;
	sf::Texture texture;
	sf::Texture textureAtak;
	sf::Clock animationClock;
	int currentFrame;
	sf::IntRect ramka;
	float velocity = 0.f;
	float gravity = 0.5f;
	float jumpSpeed = -15.f;
	bool czygleba = false;
	float groundLevel = 900.f;
	bool ruch = false;
	float mapaLimit = 0.f;
	Stan obecnyStan = Stan::IDLE;
	sf::Clock attackClock;
	float attackDuration = 0.4f;
	int AttackFrame;
	bool combo = false;
	sf::Vector2f lastMovement;
	bool attackDamageDealt = false;
	bool red = false;
	sf::Clock hurtClock;
	
	sf::SoundBuffer punchBuffer;
	sf::SoundBuffer kickBuffer;
	sf::Sound punchSound;
	sf::Sound kickSound;

public:
	gracz(std::string name, float maxHp, std::string fpath, std::string fpathAtak);
	float takeDmg(float x);
	float getHp();
	void update();
	void handleInput();
	void draw(sf::RenderWindow& window);
	void setPosition(float x, float y) {
		sprite.setPosition(x, y);
	}
	sf::Vector2f getPosition();
	void ustawBariere(const tlo& mapa);
	sf::FloatRect getHitbox() const;
	sf::FloatRect getBodyBounds() const;
	void moveIfPossible(sf::Vector2f velocity, const sf::FloatRect& obstacle);
	bool isAttacking() const;
	sf::Vector2f getMovement() const;
	bool hasDealtDamage() const { return attackDamageDealt; }
	void setDamageDealt(bool status) { attackDamageDealt = status; }
	float AD() const;
};