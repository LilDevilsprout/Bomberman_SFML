#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

#include "Player.h"
#include "Bomb.h"
#include "Explosion.h"
#include "Wall.h"
#include "GameManager.h"
#include "Collision.h"

#define WINDOW_HEIGHT 1080
#define WINDOW_WIDTH 1920

int main()
{
    Player player1{ sf::Vector2f{ 500, 500 } , 50 };
    Player player2{ sf::Vector2f{ 600, 500 } , 50 };

    std::unique_ptr<Wall> wallSquare1 = std::make_unique<Wall>(sf::Vector2f{ 450, 450 }, sf::Vector2f{ 250, 250 });
    std::unique_ptr<Wall> wallSquare2 = std::make_unique<Wall>(sf::Vector2f{ 450, 700 }, sf::Vector2f{ 250, 250 });
    std::unique_ptr<Wall> wallSquare3 = std::make_unique<Wall>(sf::Vector2f{ 450, 950 } , sf::Vector2f{ 250, 250 });
    
    std::unique_ptr<Wall> wallBorderUp = std::make_unique<Wall>(sf::Vector2f{ 1825, 200 } , sf::Vector2f{ 3500, 200 });
    std::unique_ptr<Wall> wallBorderDown = std::make_unique<Wall>(sf::Vector2f{ 1825, 1050 } , sf::Vector2f{ 3500, 200 });
    std::unique_ptr<Wall> wallBorderLeft = std::make_unique<Wall>(sf::Vector2f{ 175, 1000 } , sf::Vector2f{ 200, 1700 });
    std::unique_ptr<Wall> wallBorderRight = std::make_unique<Wall>(sf::Vector2f{ 1825, 1000 } , sf::Vector2f{ 200, 1700 });

    std::vector<std::unique_ptr<Wall>> wallsList;

    wallsList.push_back(std::move(wallBorderUp));
    wallsList.push_back(std::move(wallBorderDown));
    wallsList.push_back(std::move(wallBorderLeft));
    wallsList.push_back(std::move(wallBorderRight));
    wallsList.push_back(std::move(wallSquare1));
    wallsList.push_back(std::move(wallSquare2));
    wallsList.push_back(std::move(wallSquare3));    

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

        // Test
        //std::cout << player.movingDir.x << " , " << player.movingDir.y << std::endl;
        // sf::RectangleShape wallShape = wall1.Draw(window);
        // sf::CircleShape playerShape = player.Draw(window);
        // std::cout << wallShape.getPosition().x << " , " << wallShape.getPosition().y << "----------" << playerShape.getPosition().x << " , " << playerShape.getPosition().y << std::endl;
        
        // Draw
        window.clear();
        gameManager.Draw(window, shape);

        // Destroy
    }
}