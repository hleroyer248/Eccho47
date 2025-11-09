#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Enemy.h"

struct SpawnPoint
{
    EnemyType type;
    sf::Vector2f position;
};

class MapData
{
public:
    MapData();
    void buildLevel(int id);
    const std::vector<SpawnPoint>& getSpawns() const;
    int getId() const;
private:
    int levelId;
    std::vector<SpawnPoint> spawns;
};


