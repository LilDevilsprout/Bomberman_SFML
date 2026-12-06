#pragma once
#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Bomb.h"
#include "Explosion.h"
#include "Wall.h"
#include "Collision.h"

#define WINDOW_HEIGHT 1080
#define WINDOW_WIDTH 1920

namespace // define Update, Draw and Destroy in here it'll be cleaner
{
    Collision check;

    Player player{ sf::Vector2f { 500, 500} , 50 };

    Wall wall1{ sf::Vector2f { 350, 800} , sf::Vector2f { 120, 120 } };
    std::vector<Wall> walls { wall1 };

    sf::CircleShape debugCercle;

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
        player.movingDir.x *= player.speed;
        player.movingDir.y *= player.speed;

        
        debugCercle.setRadius(20);
        debugCercle.setOrigin({ 20, 20 });

        // Collision::CollisionSide side = check.checkCircleRectCollision(player.Draw(), wall1.Draw(), &debugCercle);
        // float strength = check.sdRoundBox(player.GetPosition() - wall1.position, wall1.size, player.Draw().getRadius());
        // player.CheckCollision(side, strength);
        //std::cout << strength << std::endl;
        player.DoCollision(walls);

        //player.SimulateMove(player.movingDir, deltaTime, walls);
        player.MovePlayer(player.movingDir, deltaTime, walls);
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

        // Test
        //std::cout << player.movingDir.x << " , " << player.movingDir.y << std::endl;
        // sf::RectangleShape wallShape = wall1.Draw(window);
        // sf::CircleShape playerShape = player.Draw(window);
        // std::cout << wallShape.getPosition().x << " , " << wallShape.getPosition().y << "----------" << playerShape.getPosition().x << " , " << playerShape.getPosition().y << std::endl;
        
        // Draw
        window.clear();
        window.draw(shape);
        player.Draw(&window);
        window.draw(debugCercle);
        for (Wall &wall : walls)
        {
            wall.Draw(&window);
        }
        window.display();

        // Destroy
    }
}