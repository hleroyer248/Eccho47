#include "Menu.h"

Menu::Menu(sf::RenderWindow& win)
    : window(win)
{
    loadFont();

    title = std::make_unique<sf::Text>(font, "ECCHO 47", 60);
    title->setFillColor(sf::Color::White);
    title->setPosition({ 100.f, 40.f });

    startButton.setSize({ 260.f, 70.f });
    startButton.setFillColor(sf::Color(50, 50, 180));
    startButton.setPosition({ 120.f, 160.f });
    startText = std::make_unique<sf::Text>(font, "Start", 30);
    startText->setFillColor(sf::Color::White);
    startText->setPosition({ 150.f, 175.f });

    quitButton.setSize({ 260.f, 70.f });
    quitButton.setFillColor(sf::Color(180, 50, 50));
    quitButton.setPosition({ 120.f, 260.f });
    quitText = std::make_unique<sf::Text>(font, "Quit", 30);
    quitText->setFillColor(sf::Color::White);
    quitText->setPosition({ 160.f, 275.f });

    level1Button.setSize({ 260.f, 70.f });
    level1Button.setFillColor(sf::Color(40, 160, 40));
    level1Button.setPosition({ 120.f, 160.f });
    level1Text = std::make_unique<sf::Text>(font, "1 - la fuite", 30);
    level1Text->setFillColor(sf::Color::White);
    level1Text->setPosition({ 130.f, 175.f });

    level2Button.setSize({ 260.f, 70.f });
    level2Button.setFillColor(sf::Color(160, 160, 40));
    level2Button.setPosition({ 120.f, 260.f });
    level2Text = std::make_unique<sf::Text>(font, "2 - la contre attaque", 30);
    level2Text->setFillColor(sf::Color::White);
    level2Text->setPosition({ 130.f, 275.f });

    backButton.setSize({ 160.f, 50.f });
    backButton.setFillColor(sf::Color(120, 120, 120));
    backButton.setPosition({ 120.f, 360.f });
    backText = std::make_unique<sf::Text>(font, "Back", 25);
    backText->setFillColor(sf::Color::White);
    backText->setPosition({ 150.f, 370.f });
}

bool Menu::loadFont()
{
    return font.openFromFile("assets/fonts/arial.ttf");
}

void Menu::activateMainMenu() {}
void Menu::activateLevelMenu() {}

int Menu::handleMainEvent(const sf::Event& event)
{
    if (const auto* m = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (m->button == sf::Mouse::Button::Left)
        {
            sf::Vector2f pos((float)m->position.x, (float)m->position.y);
            if (startButton.getGlobalBounds().contains(pos)) return 1;
            if (quitButton.getGlobalBounds().contains(pos)) return 2;
        }
    }
    return 0;
}

int Menu::handleLevelEvent(const sf::Event& event)
{
    if (const auto* m = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (m->button == sf::Mouse::Button::Left)
        {
            sf::Vector2f pos((float)m->position.x, (float)m->position.y);
            if (level1Button.getGlobalBounds().contains(pos)) return 1;
            if (level2Button.getGlobalBounds().contains(pos)) return 2;
            if (backButton.getGlobalBounds().contains(pos)) return 3;
        }
    }
    return 0;
}

void Menu::drawMain()
{
    window.draw(*title);
    window.draw(startButton);
    window.draw(*startText);
    window.draw(quitButton);
    window.draw(*quitText);
}

void Menu::drawLevel()
{
    window.draw(*title);
    window.draw(level1Button);
    window.draw(*level1Text);
    window.draw(level2Button);
    window.draw(*level2Text);
    window.draw(backButton);
    window.draw(*backText);
}
