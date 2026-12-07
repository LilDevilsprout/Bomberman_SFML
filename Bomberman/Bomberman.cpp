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
    Player player1{ sf::Vector2f{ 500, 500 } , 40 };
    Player player2{ sf::Vector2f{ 600, 500 } , 40 };

    std::unique_ptr<Wall> wallSquare1 = std::make_unique<Wall>(sf::Vector2f{ 400, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare2 = std::make_unique<Wall>(sf::Vector2f{ 400, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare3 = std::make_unique<Wall>(sf::Vector2f{ 400, 800 }, sf::Vector2f{ 100, 100 });

    std::unique_ptr<Wall> wallSquare4 = std::make_unique<Wall>(sf::Vector2f{ 600, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare5 = std::make_unique<Wall>(sf::Vector2f{ 600, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare6 = std::make_unique<Wall>(sf::Vector2f{ 600, 800 }, sf::Vector2f{ 100, 100 });

    std::unique_ptr<Wall> wallSquare7 = std::make_unique<Wall>(sf::Vector2f{ 800, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare8 = std::make_unique<Wall>(sf::Vector2f{ 800, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare9 = std::make_unique<Wall>(sf::Vector2f{ 800, 800 }, sf::Vector2f{ 100, 100 });

    std::unique_ptr<Wall> wallSquare10 = std::make_unique<Wall>(sf::Vector2f{ 1000, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare11 = std::make_unique<Wall>(sf::Vector2f{ 1000, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare12 = std::make_unique<Wall>(sf::Vector2f{ 1000, 800 }, sf::Vector2f{ 100, 100 });

    std::unique_ptr<Wall> wallSquare13 = std::make_unique<Wall>(sf::Vector2f{ 1200, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare14 = std::make_unique<Wall>(sf::Vector2f{ 1200, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare15 = std::make_unique<Wall>(sf::Vector2f{ 1200, 800 }, sf::Vector2f{ 100, 100 });

    std::unique_ptr<Wall> wallSquare16 = std::make_unique<Wall>(sf::Vector2f{ 1400, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare17 = std::make_unique<Wall>(sf::Vector2f{ 1400, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare18 = std::make_unique<Wall>(sf::Vector2f{ 1400, 800 }, sf::Vector2f{ 100, 100 });

    std::unique_ptr<Wall> wallSquare19 = std::make_unique<Wall>(sf::Vector2f{ 1600, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare20 = std::make_unique<Wall>(sf::Vector2f{ 1600, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare21 = std::make_unique<Wall>(sf::Vector2f{ 1600, 800 }, sf::Vector2f{ 100, 100 });
    
    std::unique_ptr<Wall> wallBorderUp = std::make_unique<Wall>(sf::Vector2f{ 1000, 200 } , sf::Vector2f{ 1600, 100 });
    std::unique_ptr<Wall> wallBorderDown = std::make_unique<Wall>(sf::Vector2f{ 1000, 1000 } , sf::Vector2f{ 1600, 100 });
    std::unique_ptr<Wall> wallBorderLeft = std::make_unique<Wall>(sf::Vector2f{ 175, 600 } , sf::Vector2f{ 100, 900 });
    std::unique_ptr<Wall> wallBorderRight = std::make_unique<Wall>(sf::Vector2f{ 1825, 600 } , sf::Vector2f{ 100, 900 });

    std::vector<std::unique_ptr<Wall>> wallsList;

    wallsList.push_back(std::move(wallBorderUp));
    wallsList.push_back(std::move(wallBorderDown));
    wallsList.push_back(std::move(wallBorderLeft));
    wallsList.push_back(std::move(wallBorderRight));
    wallsList.push_back(std::move(wallSquare1));
    wallsList.push_back(std::move(wallSquare2));
    wallsList.push_back(std::move(wallSquare3));
    wallsList.push_back(std::move(wallSquare4));
    wallsList.push_back(std::move(wallSquare5));
    wallsList.push_back(std::move(wallSquare6));
    wallsList.push_back(std::move(wallSquare7));
    wallsList.push_back(std::move(wallSquare8));
    wallsList.push_back(std::move(wallSquare9));
    wallsList.push_back(std::move(wallSquare10));
    wallsList.push_back(std::move(wallSquare11));
    wallsList.push_back(std::move(wallSquare12));
    wallsList.push_back(std::move(wallSquare13));
    wallsList.push_back(std::move(wallSquare14));
    wallsList.push_back(std::move(wallSquare15));
    wallsList.push_back(std::move(wallSquare16));
    wallsList.push_back(std::move(wallSquare17));
    wallsList.push_back(std::move(wallSquare18));
    wallsList.push_back(std::move(wallSquare19));
    wallsList.push_back(std::move(wallSquare20));
    wallsList.push_back(std::move(wallSquare21));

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