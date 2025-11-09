#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Player.h"
#include "Enemy.h"
#include "Item.h"
#include "Bullet.h"
#include "EnemyBullet.h"
#include "MapData.h"
#include "Spawner.h"
#include "Event.h"

class Level
{
public:
    Level(sf::RenderWindow& win, int id, sf::Font& f);
    ~Level();
    void handleEvent(const sf::Event& event);
    void update(float dt);
    void draw(sf::RenderWindow& win);
    bool isFinished() const;
    bool isPlayerDead() const;

private:
    sf::RenderWindow& window;
    int levelId;
    Player player;
    std::vector<Enemy> enemies;
    std::vector<Item> items;
    std::vector<Bullet> bullets;
    std::vector<EnemyBullet> enemyBullets;
    MapData map;
    Spawner spawner;
    EventManager eventManager;
    sf::Font& font;

    sf::Text* storyText;
    sf::Text* timerText;
    sf::Text* pickupText;

    sf::RectangleShape hpBarBack;
    sf::RectangleShape hpBarFront;

    float storyTimer;
    float levelTimer;
    float freezeTimer;
    float doubleDamageTimer;
    float pickupTimer;

    bool freezeActive;
    bool doubleDamageActive;
    bool levelFinished;

    bool allowR1;
    bool allowR3;

    bool slowPlayer;
    float slowTimer;

    bool buffPlayer;
    bool removeItems;
    bool specialPhase;
    bool spawnBoss;
    bool bossPhase2;
    bool bossSpawnedOnce;
    float bossShootTimer;

    int enemyExtraHP;
    float enemySpeedMult;
    float spawnRateFactor;
    bool spawnersStopped;

    std::vector<sf::Shape*> legendShapes;
    std::vector<sf::Text*> legendLabels;
    sf::RectangleShape legendBackground;

    void updateHealthBar();
    void spawnItemForEnemy(const Enemy& e);
    void applyItem(ItemType t);
    void killAllRobots();
};
