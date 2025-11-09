#pragma once
#include <SFML/Graphics.hpp>
#include <memory>

class Menu
{
public:
    Menu(sf::RenderWindow& win);
    void activateMainMenu();
    void activateLevelMenu();
    int handleMainEvent(const sf::Event& event);
    int handleLevelEvent(const sf::Event& event);
    void drawMain();
    void drawLevel();
private:
    sf::RenderWindow& window;
    sf::Font font;
    std::unique_ptr<sf::Text> title;
    sf::RectangleShape startButton;
    std::unique_ptr<sf::Text> startText;
    sf::RectangleShape quitButton;
    std::unique_ptr<sf::Text> quitText;
    sf::RectangleShape level1Button;
    std::unique_ptr<sf::Text> level1Text;
    sf::RectangleShape level2Button;
    std::unique_ptr<sf::Text> level2Text;
    sf::RectangleShape backButton;
    std::unique_ptr<sf::Text> backText;
    bool loadFont();
};
