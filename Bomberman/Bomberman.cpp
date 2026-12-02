#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Bomb.h"

#define WINDOW_HEIGHT 1080
#define WINDOW_WIDTH 1920

namespace // define Update, Draw and Destroy in here it'll be cleaner
{
    Player player{ sf::Vector2f { 500, 500} , sf::Vector2f { 100, 200 } };

    void Update(float deltaTime)
    {
        player.movingDir = sf::Vector2f{ 0 , 0 };

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        {
            player.movingDir.y = -1.f;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        {
            player.movingDir.y = 1.f;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        {
            player.movingDir.x = -1.f;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        {
            player.movingDir.x = 1.f;
        }

        if (player.movingDir.x != 0 && player.movingDir.y != 0)
        {
            float magnitude = std::sqrt(player.movingDir.x * player.movingDir.x + player.movingDir.y * player.movingDir.y);
            player.movingDir.x /= magnitude;
            player.movingDir.y /= magnitude;
        }
        player.movingDir.x *= 500;
        player.movingDir.y *= 500;

        player.MovePlayer(player.movingDir, deltaTime);
        player.ClampPlayer({ WINDOW_WIDTH, WINDOW_HEIGHT });
    }
}

int main()
{

    sf::RenderWindow window(sf::VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }), "SFML works!");
    sf::RectangleShape shape(sf::Vector2f { WINDOW_WIDTH, WINDOW_HEIGHT });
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
        Update(deltaTime);
        std::cout << player.GetPosition().x << player.GetPosition().y << std::endl;

        // Draw
        window.clear();
        window.draw(shape);
        player.Draw(window);
        window.display();

        // Destroy
    }
}