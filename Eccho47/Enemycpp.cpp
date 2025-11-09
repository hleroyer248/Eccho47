#include "Enemy.h"
#include <cmath>
#include <SFML/System/Angle.hpp>

Enemy::Enemy()
    : shape(nullptr), type(EnemyType::Robot1), hp(1), speed(1.f), alive(true)
{
    setType(EnemyType::Robot1);
}

Enemy::Enemy(EnemyType t)
    : shape(nullptr), type(t), hp(1), speed(1.f), alive(true)
{
    setType(t);
}

void Enemy::setType(EnemyType t)
{
    type = t;
    delete shape;
    shape = nullptr;

    if (type == EnemyType::Robot1)
    {
        hp = 1;
        speed = 1.2f;
        auto s = new sf::CircleShape(20.f, 3);
        s->setFillColor(sf::Color::Red);
        s->setOrigin({ 20.f, 20.f });
        shape = s;
    }
    else if (type == EnemyType::Robot2)
    {
        hp = 1;
        speed = 1.f;
        auto s = new sf::RectangleShape({ 40.f, 40.f });
        s->setFillColor(sf::Color(255, 0, 0));
        s->setOrigin({ 20.f, 20.f });
        shape = s;
    }
    else if (type == EnemyType::Robot3)
    {
        hp = 3;
        speed = 0.5f;
        auto s = new sf::CircleShape(25.f);
        s->setFillColor(sf::Color(180, 0, 0));
        s->setOrigin({ 25.f, 25.f });
        shape = s;
    }
    else if (type == EnemyType::Robot4)
    {
        hp = 15;
        speed = 0.8f;
        auto s = new sf::CircleShape(35.f, 5);
        s->setFillColor(sf::Color(120, 0, 180));
        s->setOrigin({ 35.f, 35.f });
        shape = s;
    }
}

void Enemy::setPosition(sf::Vector2f pos)
{
    if (shape) shape->setPosition(pos);
}

sf::Vector2f Enemy::getPosition() const
{
    if (shape) return shape->getPosition();
    return { 0.f, 0.f };
}

void Enemy::setSpeed(float s)
{
    speed = s;
}

float Enemy::getSpeed() const
{
    return speed;
}

void Enemy::addHP(int v)
{
    hp += v;
    if (hp < 1) hp = 1;
}

int Enemy::getHP() const
{
    return hp;
}

void Enemy::update(float dt, sf::Vector2f playerPos, bool frozen)
{
    if (!alive || !shape) return;
    if (frozen) return;

    sf::Vector2f pos = shape->getPosition();
    sf::Vector2f dir = playerPos - pos;
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len > 0.f)
    {
        dir /= len;
        shape->move(dir * speed * 60.f * dt);
    }
}

void Enemy::draw(sf::RenderWindow& win)
{
    if (alive && shape)
        win.draw(*shape);
}

sf::FloatRect Enemy::getBounds() const
{
    if (shape) return shape->getGlobalBounds();
    return sf::FloatRect();
}

void Enemy::takeDamage(int dmg)
{
    hp -= dmg;
    if (hp <= 0)
        alive = false;
}

bool Enemy::isAlive() const
{
    return alive;
}

EnemyType Enemy::getType() const
{
    return type;
}
