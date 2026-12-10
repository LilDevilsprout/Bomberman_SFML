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
    Player player1{ sf::Vector2f{ 195, 300 } , 40 };    //initial pos at top left corner
    Player player2{ sf::Vector2f{ 1680, 890 } , 40 };   //initial pos at bottom right corner

#pragma region Walls creation
    std::vector<std::unique_ptr<Wall>> wallsList;

    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            wallsList.push_back(std::make_unique<Wall>(sf::Vector2f{ 365.f + (i*200.f), 400.f + (j*200.f) }, sf::Vector2f{ 100.f, 100.f }));
        }
    }

    wallsList.push_back(std::make_unique<Wall>(sf::Vector2f{ 975, 200 }, sf::Vector2f{ 1600, 100 }));   //wall border up
    wallsList.push_back(std::make_unique<Wall>(sf::Vector2f{ 975, 1000 }, sf::Vector2f{ 1600, 100 }));  //wall border down
    wallsList.push_back(std::make_unique<Wall>(sf::Vector2f{ 125, 600 }, sf::Vector2f{ 100, 900 }));    //wall border left
    wallsList.push_back(std::make_unique<Wall>(sf::Vector2f{ 1800, 600 }, sf::Vector2f{ 100, 900 }));   //wall border right
#pragma endregion

    GameManager gameManager(120.f, player1, player2, wallsList, WINDOW_HEIGHT, WINDOW_WIDTH);

    sf::RectangleShape playButton(sf::Vector2f{ 300, 150 });
    playButton.setOrigin({ (playButton.getSize().x / 2), (playButton.getSize().x / 2) });
    sf::RectangleShape quitButton(sf::Vector2f{ 300, 150 });
    quitButton.setOrigin({ (quitButton.getSize().x / 2), (quitButton.getSize().x / 2) });
    sf::RectangleShape againButton(sf::Vector2f{ 300, 150 });
    againButton.setOrigin({ (againButton.getSize().x / 2), (againButton.getSize().x / 2) });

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

        // close window on "escape" key pressed
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
        {
            gameManager.currentState = GameState::onMenu;
            // window.close();
        }

        // Game State
        if (gameManager.currentState == GameState::isPlaying) // Is playing
        {
            // Update
            gameManager.Update(deltaTime);
            
            // Draw
            window.clear();
            gameManager.Draw(window, shape);
        }
        else if (gameManager.currentState == GameState::onMenu)// Is in the menu
        {
            // Update
            gameManager.UpdateMenu(deltaTime, window, 120.f);

            // Draw
            window.clear();
            gameManager.DrawMenu(window, shape);
        }
        else if (gameManager.currentState == GameState::onResult)
        {
            // Update
            gameManager.Results(window, 120.f);

            // Draw
            window.clear();
            gameManager.DrawResults(window, shape);
        }
        
        // Destroy
    }
}