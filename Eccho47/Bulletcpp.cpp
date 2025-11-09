#include "Bullet.h"
#include <cmath>

Bullet::Bullet() : alive(false), damage(1)
{
    shape.setSize({ 10.f, 4.f });
    shape.setOrigin({ 5.f, 2.f });
    shape.setFillColor(sf::Color::Cyan);
}

void Bullet::init(sf::Vector2f start, sf::Vector2f target, int dmg)
{
    shape.setPosition(start);
    sf::Vector2f dir = target - start;
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len == 0.f) len = 1.f;
    dir /= len;
    velocity = dir * 420.f;
    shape.setRotation(sf::degrees(std::atan2(dir.y, dir.x) * 180.f / 3.1415926f));
    alive = true;
    damage = dmg;
}

void Bullet::update(float dt)
{
    if (!alive) return;
    shape.move(velocity * dt);
    sf::Vector2f p = shape.getPosition();
    if (p.x < -50.f || p.x > 3000.f || p.y < -50.f || p.y > 2000.f)
    {
        alive = false;
    }
}

void Bullet::draw(sf::RenderWindow& win)
{
    if (alive) win.draw(shape);
}

sf::FloatRect Bullet::getBounds() const
{
    return shape.getGlobalBounds();
}

bool Bullet::isAlive() const
{
    return alive;
}

int Bullet::getDamage() const
{
    return damage;
}

void Bullet::setAlive(bool state)
{
    alive = state;
}
