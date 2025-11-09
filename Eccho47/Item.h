#pragma once
#include <SFML/Graphics.hpp>

enum class ItemType
{
    Heal,
    Freeze,
    DoubleDamage,
    Nuke
};

class Item
{
public:
    Item();
    void create(ItemType t, sf::Vector2f pos);
    void draw(sf::RenderWindow& win);
    sf::FloatRect getBounds() const;
    ItemType getType() const;
    bool isAlive() const;
    void destroy();
private:
    ItemType type;
    sf::RectangleShape rect;
    sf::ConvexShape tri;
    bool alive;
};


