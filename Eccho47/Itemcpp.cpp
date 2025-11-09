#include "Item.h"

Item::Item() : type(ItemType::Heal), alive(false) {}

void Item::create(ItemType t, sf::Vector2f pos)
{
    type = t;
    alive = true;
    if (t == ItemType::Nuke)
    {
        tri.setPointCount(3);
        tri.setPoint(0, { 0.f, -12.f });
        tri.setPoint(1, { 12.f, 12.f });
        tri.setPoint(2, { -12.f, 12.f });
        tri.setFillColor(sf::Color::Red);
        tri.setPosition(pos);
    }
    else
    {
        rect.setSize({ 20.f, 20.f });
        rect.setOrigin({ 10.f, 10.f });
        rect.setPosition(pos);
        if (t == ItemType::Heal) rect.setFillColor(sf::Color::Green);
        else if (t == ItemType::Freeze) rect.setFillColor(sf::Color(80, 80, 255));
        else if (t == ItemType::DoubleDamage) rect.setFillColor(sf::Color::Yellow);
    }
}

void Item::draw(sf::RenderWindow& win)
{
    if (!alive) return;
    if (type == ItemType::Nuke) win.draw(tri);
    else win.draw(rect);
}

sf::FloatRect Item::getBounds() const
{
    if (!alive) return sf::FloatRect();
    if (type == ItemType::Nuke) return tri.getGlobalBounds();
    return rect.getGlobalBounds();
}

ItemType Item::getType() const { return type; }
bool Item::isAlive() const { return alive; }
void Item::destroy() { alive = false; }
