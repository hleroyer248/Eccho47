#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Enemy.h"
#include "MapData.h"

class Spawner
{
public:
    Spawner();
    void init(const MapData& map);
    void update(float dt,
        std::vector<Enemy>& enemies,
        bool allowR1,
        bool allowR3,
        int extraHP,
        float enemySpeedMult,
        float rateFactor);

private:
    int levelId;

    std::vector<sf::Vector2f> robot1Spawns;
    std::vector<sf::Vector2f> robot2Spawns;
    std::vector<sf::Vector2f> robot3Spawns;
    std::vector<sf::Vector2f> robot4Spawns;

    float baseR1;
    float baseR2;
    float baseR3;

    float timerR1;
    float timerR2;
    float timerR3;
    bool bossSpawned;
};



