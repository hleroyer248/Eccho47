#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "Menu.h"
#include "Level.h"

enum class GameState
{
    MenuMain,
    MenuLevelSelect,
    LevelRunning,
    LevelFinished,
    PlayerDead
};

class Game
{
public:
    Game(sf::RenderWindow& win);
    void run();
private:
    sf::RenderWindow& window;
    GameState state;
    Menu menu;
    int chosenLevel;
    std::unique_ptr<Level> level;
    sf::Font font;
    std::unique_ptr<sf::Text> endText;
    bool loadFont();
    void processEvents();
    void update(float dt);
    void render();
    void startLevel(int id);
};
