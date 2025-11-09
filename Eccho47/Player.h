#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Bullet.h"

class Player
{
public:
    Player();
    void setWindow(sf::RenderWindow* win);
    void update(float dt);
    void draw(sf::RenderWindow& win);
    void handleShoot(std::vector<Bullet>& bullets, sf::Vector2f target, bool rapidFire);
    sf::FloatRect getBounds() const;
    sf::Vector2f getPosition() const;
    void takeDamage(int dmg);
    bool canTakeDamage() const;
    void resetDamageCooldown();
    int getHP() const;
    void heal(int amount);
    void setFreeze(bool f);
    bool isFrozen() const;
    void setFireRateMultiplier(float mult);
    void setSpeedMultiplier(float mult);

private:
    sf::RenderWindow* window;
    sf::RectangleShape body;
    float baseSpeed;
    float speedMultiplier;
    int hp;
    bool frozen;
    float damageCooldown;
    float damageTimer;

    float shootCooldown;
    float shootTimer;
    float fireRateMultiplier;
};
