#include "MapData.h"

MapData::MapData() : levelId(0) {}

void MapData::buildLevel(int id)
{
    levelId = id;
    spawns.clear();

    if (id == 1)
    {
        spawns.push_back({ EnemyType::Robot2, {100.f, 100.f} });
        spawns.push_back({ EnemyType::Robot2, {1100.f, 100.f} });
        spawns.push_back({ EnemyType::Robot2, {100.f, 700.f} });
        spawns.push_back({ EnemyType::Robot2, {1100.f, 700.f} });
        spawns.push_back({ EnemyType::Robot1, {600.f, 100.f} });
        spawns.push_back({ EnemyType::Robot1, {600.f, 700.f} });
        spawns.push_back({ EnemyType::Robot3, {1150.f, 400.f} });
    }
    else if (id == 2)
    {
    }
    else
    {
        spawns.push_back({ EnemyType::Robot1, {300.f, 300.f} });
    }
}

const std::vector<SpawnPoint>& MapData::getSpawns() const
{
    return spawns;
}

int MapData::getId() const
{
    return levelId;
}
