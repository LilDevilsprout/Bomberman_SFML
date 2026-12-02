#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Bomb.h"

int main()
{
    Player player{ sf::Vector2f { 500, 500} , sf::Vector2f { 100, 200 } };

    sf::RenderWindow window(sf::VideoMode({ 1920, 1080 }), "SFML works!");
    sf::RectangleShape shape(sf::Vector2f {1920 , 1080});
    shape.setFillColor(sf::Color(100, 255, 100));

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
        player.MovePlayer({ 150, 0 }, deltaTime);
        player.ClampPlayer(window.getSize());
        if (player.GetPosition().x > window.getSize().x)
        {
            player.SetAlive(false);
        }

        // Draw
        window.clear();
        window.draw(shape);
        player.Draw(window);
        window.display();

        // Destroy
    }
}