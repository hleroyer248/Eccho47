#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Enemy.h"

class EventManager
{
private:
    sf::Font& font;
    int levelId;
    sf::Text* currentText;
    float displayTime;
    float eventClock;

    bool event1;
    bool event2;
    bool event3;
    bool event4;
    bool event5;
    bool event6;
    bool event7;
    bool event8;
    bool event9;
    bool event10;

public:
    EventManager(sf::Font& f, int level);
    ~EventManager();

    void showMessage(const std::string& msg, float duration = 4.f);
    void update(float time,
        std::vector<Enemy>& enemies,
        bool& allowR1,
        bool& allowR3,
        bool& levelFinished,
        bool& slowPlayer,
        bool& buffPlayer,
        bool& removeItems,
        bool& specialPhase,
        bool& spawnBoss,
        bool& bossPhase2);

    void draw(sf::RenderWindow& win);
};



