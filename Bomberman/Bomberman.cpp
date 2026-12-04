#include <SFML/Graphics.hpp>
#include <vector>

#include "Player.h"
#include "Bomb.h"
#include "Explosion.h"
#include "Wall.h"
#include "GameManager.h"

#define WINDOW_HEIGHT 1080
#define WINDOW_WIDTH 1920

int main()
{
    Player player1{ sf::Vector2f{ 500, 500 } , sf::Vector2f{ 100, 200 } };
    Player player2{ sf::Vector2f{ 600, 500 } , sf::Vector2f{ 100, 200 } };

    Wall wallSquare{ sf::Vector2f{ 300, 300 } , sf::Vector2f{ 300, 300 } };
    std::vector<Wall> wallsList{ wallSquare };

    GameManager gameManager(120.f, player1, player2, wallsList, WINDOW_HEIGHT, WINDOW_WIDTH);

    sf::RenderWindow window(sf::VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }), "BomberGuys!");
    sf::RectangleShape shape(sf::Vector2f { WINDOW_WIDTH, WINDOW_HEIGHT });

    sf::Clock clock;

    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();

        // Input
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // Update
        gameManager.Update(deltaTime);

        // Draw
        window.clear();
        gameManager.Draw(window, shape);

        // Destroy
    }
}