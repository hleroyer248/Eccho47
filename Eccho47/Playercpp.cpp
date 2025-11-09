#include "Player.h"
#include <cmath>
#include <SFML/System/Angle.hpp>

Player::Player()
    : window(nullptr),
    baseSpeed(180.f),
    speedMultiplier(1.f),
    hp(3),
    frozen(false),
    damageCooldown(1.f),
    damageTimer(0.f),
    shootCooldown(0.5f),
    shootTimer(0.f),
    fireRateMultiplier(1.f)
{
    body.setSize({ 40.f, 40.f });
    body.setFillColor(sf::Color::Blue);
    body.setOrigin({ 20.f, 20.f });
    body.setPosition({ 600.f, 400.f });
}

void Player::setWindow(sf::RenderWindow* win)
{
    window = win;
}

void Player::update(float dt)
{
    if (!window) return;

    if (damageTimer > 0.f)
        damageTimer -= dt;

    if (shootTimer > 0.f)
        shootTimer -= dt;

    sf::Vector2f move(0.f, 0.f);
    if (!frozen)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z)) move.y -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) move.y += 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)) move.x -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) move.x += 1.f;
    }

    float len = std::sqrt(move.x * move.x + move.y * move.y);
    if (len > 0.f)
    {
        move /= len;
        float speed = baseSpeed * speedMultiplier;
        body.move(move * speed * dt);
    }

    sf::Vector2f pos = body.getPosition();
    sf::Vector2f halfSize = body.getSize() / 2.f;
    sf::Vector2u winSize = window->getSize();

    if (pos.x - halfSize.x < 0.f) pos.x = halfSize.x;
    if (pos.x + halfSize.x > (float)winSize.x) pos.x = (float)winSize.x - halfSize.x;
    if (pos.y - halfSize.y < 0.f) pos.y = halfSize.y;
    if (pos.y + halfSize.y > (float)winSize.y) pos.y = (float)winSize.y - halfSize.y;

    body.setPosition(pos);

    sf::Vector2i mpos = sf::Mouse::getPosition(*window);
    sf::Vector2f ppos = body.getPosition();
    float dx = (float)mpos.x - ppos.x;
    float dy = (float)mpos.y - ppos.y;
    float angle = std::atan2(dy, dx) * 180.f / 3.14159265f;
    body.setRotation(sf::degrees(angle + 90.f));
}

void Player::draw(sf::RenderWindow& win)
{
    win.draw(body);
}

void Player::handleShoot(std::vector<Bullet>& bullets, sf::Vector2f target, bool rapidFire)
{
    float actualCooldown = shootCooldown / fireRateMultiplier;

    if (shootTimer <= 0.f)
    {
        Bullet b;
        b.init(body.getPosition(), target, 1);
        bullets.push_back(b);
        shootTimer = actualCooldown;
    }
}

sf::FloatRect Player::getBounds() const
{
    return body.getGlobalBounds();
}

sf::Vector2f Player::getPosition() const
{
    return body.getPosition();
}

void Player::takeDamage(int dmg)
{
    if (canTakeDamage())
    {
        hp -= dmg;
        if (hp < 0) hp = 0;
        damageTimer = damageCooldown;
    }
}

bool Player::canTakeDamage() const
{
    return damageTimer <= 0.f;
}

void Player::resetDamageCooldown()
{
    damageTimer = 0.f;
}

int Player::getHP() const
{
    return hp;
}

void Player::heal(int amount)
{
    hp += amount;
    if (hp > 5) hp = 5;
}

void Player::setFreeze(bool f)
{
    frozen = f;
}

bool Player::isFrozen() const
{
    return frozen;
}

void Player::setFireRateMultiplier(float mult)
{
    fireRateMultiplier = mult;
    if (fireRateMultiplier < 0.1f) fireRateMultiplier = 0.1f;
}

void Player::setSpeedMultiplier(float mult)
{
    speedMultiplier = mult;
    if (speedMultiplier < 0.1f) speedMultiplier = 0.1f;
}
