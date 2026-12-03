#include <SFML/Graphics.hpp>
#include "Player.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 1920, 1080 }), "SFML works!");
    sf::RectangleShape shape(sf::Vector2f {1920 , 1080});
    shape.setFillColor(sf::Color(100, 255, 100));

    while (window.isOpen())
    {
        // Input
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // Update

        // Draw
        window.clear();
        window.draw(shape);
        window.display();

        // Destroy
    }
}