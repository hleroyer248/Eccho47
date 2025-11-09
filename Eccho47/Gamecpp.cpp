#include "Game.h"
#include <SFML/Graphics.hpp>
#include <optional>

Game::Game(sf::RenderWindow& win)
    : window(win),
    state(GameState::MenuMain),
    menu(win),
    chosenLevel(0)
{
    loadFont();
    endText = std::make_unique<sf::Text>(font, " ", 40);
    endText->setFillColor(sf::Color::White);
    endText->setPosition({ 100.f, 100.f });
}

bool Game::loadFont()
{
    return font.openFromFile("assets/fonts/arial.ttf");
}

void Game::run()
{
    sf::Clock clock;
    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents()
{
    while (const std::optional eventOpt = window.pollEvent())
    {
        const sf::Event& event = *eventOpt;

        if (event.is<sf::Event::Closed>())
        {
            window.close();
        }

        if (state == GameState::MenuMain)
        {
            int r = menu.handleMainEvent(event);
            if (r == 1)
            {
                state = GameState::MenuLevelSelect;
                menu.activateLevelMenu();
            }
            else if (r == 2)
            {
                window.close();
            }
        }
        else if (state == GameState::MenuLevelSelect)
        {
            int r = menu.handleLevelEvent(event);
            if (r == 1)
            {
                startLevel(1);
            }
            else if (r == 2)
            {
                startLevel(2);
            }
            else if (r == 3)
            {
                state = GameState::MenuMain;
                menu.activateMainMenu();
            }
        }
        else if (state == GameState::LevelRunning)
        {
            if (level)
            {
                level->handleEvent(event);
            }
        }
        else if (state == GameState::LevelFinished || state == GameState::PlayerDead)
        {
            if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Enter)
                {
                    state = GameState::MenuLevelSelect;
                    menu.activateLevelMenu();
                }
            }
        }
    }
}

void Game::update(float dt)
{
    if (state == GameState::LevelRunning)
    {
        if (level)
        {
            level->update(dt);
            if (level->isFinished())
            {
                state = GameState::LevelFinished;
                endText->setString("You survived. IA will return.");
            }
            else if (level->isPlayerDead())
            {
                state = GameState::PlayerDead;
                endText->setString("IA: now nothing will stop me.");
            }
        }
    }
}

void Game::render()
{
    window.clear(sf::Color(10, 10, 10));
    if (state == GameState::MenuMain)
    {
        menu.drawMain();
    }
    else if (state == GameState::MenuLevelSelect)
    {
        menu.drawLevel();
    }
    else if (state == GameState::LevelRunning)
    {
        if (level)
        {
            level->draw(window);
        }
    }
    else if (state == GameState::LevelFinished || state == GameState::PlayerDead)
    {
        window.draw(*endText);
    }
    window.display();
}

void Game::startLevel(int id)
{
    chosenLevel = id;
    level = std::make_unique<Level>(window, id, font);
    state = GameState::LevelRunning;
}

