#pragma once
#include <SFML/Graphics.hpp>

enum class EnemyType
{
    Robot1,
    Robot2,
    Robot3,
    Robot4
};

class Enemy
{
public:
    Enemy();
    Enemy(EnemyType t);

    void update(float dt, sf::Vector2f playerPos, bool frozen);
    void draw(sf::RenderWindow& win);
    sf::FloatRect getBounds() const;
    void takeDamage(int dmg);
    bool isAlive() const;
    EnemyType getType() const;

    void setType(EnemyType t);
    void setPosition(sf::Vector2f pos);
    sf::Vector2f getPosition() const;

    void setSpeed(float s);
    float getSpeed() const;

    void addHP(int v);
    int getHP() const;

private:
    sf::Shape* shape;
    EnemyType type;
    int hp;
    float speed;
    bool alive;
};
