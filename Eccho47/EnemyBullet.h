#pragma once
#include <SFML/Graphics.hpp>

class EnemyBullet
{
public:
    EnemyBullet();
    void init(sf::Vector2f start, sf::Vector2f target, int dmg);
    void update(float dt);
    void draw(sf::RenderWindow& win);
    sf::FloatRect getBounds() const;
    bool isAlive() const;
    int getDamage() const;
    void setAlive(bool v);

private:
    sf::RectangleShape shape;
    sf::Vector2f velocity;
    bool alive;
    int damage;
};


