#include <SFML/Graphics.hpp>
#include "Game.h"

int main()
{
    sf::VideoMode mode = sf::VideoMode::getDesktopMode();
    sf::RenderWindow window(mode, "ECCHO 47", sf::Style::Default, sf::State::Fullscreen);
    window.setVerticalSyncEnabled(true);

    Game game(window);
    game.run();

    return 0;
}

