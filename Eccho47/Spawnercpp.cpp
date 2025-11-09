#include "Spawner.h"
#include <cstdlib>

Spawner::Spawner()
    : levelId(0),
    baseR1(3.64f),
    baseR2(4.21f),
    baseR3(12.f),
    timerR1(0.f),
    timerR2(0.f),
    timerR3(0.f),
    bossSpawned(false)
{
}

void Spawner::init(const MapData& map)
{
    levelId = map.getId();
    robot1Spawns.clear();
    robot2Spawns.clear();
    robot3Spawns.clear();
    robot4Spawns.clear();
    bossSpawned = false;

    const auto& sp = map.getSpawns();
    if (levelId == 1)
    {
        for (const auto& s : sp)
        {
            if (s.type == EnemyType::Robot1)
                robot1Spawns.push_back(s.position);
            else if (s.type == EnemyType::Robot2)
                robot2Spawns.push_back(s.position);
            else if (s.type == EnemyType::Robot3)
                robot3Spawns.push_back(s.position);
            else if (s.type == EnemyType::Robot4)
            {
                if (levelId != 1)
                    robot4Spawns.push_back(s.position);
            }
        }
    }
    else
    {
        sf::Vector2u sz = { 1280, 800 };
        for (int i = 0; i < 4; ++i)
        {
            float x = 80.f + (std::rand() % 1100);
            float y = 80.f + (std::rand() % 650);
            robot2Spawns.push_back({ x, y });
        }
        for (int i = 0; i < 2; ++i)
        {
            float x = 200.f + (std::rand() % 900);
            float y = 120.f + i * 500.f;
            robot1Spawns.push_back({ x, y });
        }
        {
            float x = 200.f + (std::rand() % 900);
            float y = 400.f;
            robot3Spawns.push_back({ x, y });
        }
    }

    timerR1 = baseR1;
    timerR2 = baseR2;
    timerR3 = baseR3;
}

void Spawner::update(float dt,
    std::vector<Enemy>& enemies,
    bool allowR1,
    bool allowR3,
    int extraHP,
    float enemySpeedMult,
    float rateFactor)
{
    timerR1 -= dt;
    timerR2 -= dt;
    timerR3 -= dt;

    float r1 = baseR1 * rateFactor;
    float r2 = baseR2 * rateFactor;
    float r3 = baseR3 * rateFactor;

    if (timerR2 <= 0.f)
    {
        timerR2 = r2;
        for (auto& pos : robot2Spawns)
        {
            Enemy e;
            e.setType(EnemyType::Robot2);
            e.setPosition(pos);
            if (extraHP > 0) e.addHP(extraHP);
            if (enemySpeedMult != 1.f) e.setSpeed(e.getSpeed() * enemySpeedMult);
            enemies.push_back(e);
        }
    }

    if (allowR1 && timerR1 <= 0.f)
    {
        timerR1 = r1;
        for (auto& pos : robot1Spawns)
        {
            Enemy e;
            e.setType(EnemyType::Robot1);
            e.setPosition(pos);
            if (extraHP > 0) e.addHP(extraHP);
            if (enemySpeedMult != 1.f) e.setSpeed(e.getSpeed() * enemySpeedMult);
            enemies.push_back(e);
        }
    }

    if (allowR3 && timerR3 <= 0.f)
    {
        timerR3 = r3;
        for (auto& pos : robot3Spawns)
        {
            Enemy e;
            e.setType(EnemyType::Robot3);
            e.setPosition(pos);
            if (extraHP > 0) e.addHP(extraHP);
            if (enemySpeedMult != 1.f) e.setSpeed(e.getSpeed() * enemySpeedMult);
            enemies.push_back(e);
        }
    }

    if (!bossSpawned && !robot4Spawns.empty())
    {
        for (auto& pos : robot4Spawns)
        {
            Enemy e;
            e.setType(EnemyType::Robot4);
            e.setPosition(pos);
            enemies.push_back(e);
        }
        bossSpawned = true;
    }
}

