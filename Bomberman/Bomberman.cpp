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
    Player player1{ sf::Vector2f{ 195, 300 } , 40 };
    Player player2{ sf::Vector2f{ 1680, 890 } , 40 };

#pragma region Wall creation

    std::unique_ptr<Wall> wallSquare1 = std::make_unique<Wall>(sf::Vector2f{ 365, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare2 = std::make_unique<Wall>(sf::Vector2f{ 365, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare3 = std::make_unique<Wall>(sf::Vector2f{ 365, 800 }, sf::Vector2f{ 100, 100 });

    std::unique_ptr<Wall> wallSquare4 = std::make_unique<Wall>(sf::Vector2f{ 565, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare5 = std::make_unique<Wall>(sf::Vector2f{ 565, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare6 = std::make_unique<Wall>(sf::Vector2f{ 565, 800 }, sf::Vector2f{ 100, 100 });

    std::unique_ptr<Wall> wallSquare7 = std::make_unique<Wall>(sf::Vector2f{ 765, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare8 = std::make_unique<Wall>(sf::Vector2f{ 765, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare9 = std::make_unique<Wall>(sf::Vector2f{ 765, 800 }, sf::Vector2f{ 100, 100 });

    std::unique_ptr<Wall> wallSquare10 = std::make_unique<Wall>(sf::Vector2f{ 965, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare11 = std::make_unique<Wall>(sf::Vector2f{ 965, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare12 = std::make_unique<Wall>(sf::Vector2f{ 965, 800 }, sf::Vector2f{ 100, 100 });

    std::unique_ptr<Wall> wallSquare13 = std::make_unique<Wall>(sf::Vector2f{ 1165, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare14 = std::make_unique<Wall>(sf::Vector2f{ 1165, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare15 = std::make_unique<Wall>(sf::Vector2f{ 1165, 800 }, sf::Vector2f{ 100, 100 });

    std::unique_ptr<Wall> wallSquare16 = std::make_unique<Wall>(sf::Vector2f{ 1365, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare17 = std::make_unique<Wall>(sf::Vector2f{ 1365, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare18 = std::make_unique<Wall>(sf::Vector2f{ 1365, 800 }, sf::Vector2f{ 100, 100 });

    std::unique_ptr<Wall> wallSquare19 = std::make_unique<Wall>(sf::Vector2f{ 1565, 400 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare20 = std::make_unique<Wall>(sf::Vector2f{ 1565, 600 }, sf::Vector2f{ 100, 100 });
    std::unique_ptr<Wall> wallSquare21 = std::make_unique<Wall>(sf::Vector2f{ 1565, 800 }, sf::Vector2f{ 100, 100 });

    std::unique_ptr<Wall> wallBorderUp = std::make_unique<Wall>(sf::Vector2f{ 975, 200 }, sf::Vector2f{ 1600, 100 });
    std::unique_ptr<Wall> wallBorderDown = std::make_unique<Wall>(sf::Vector2f{ 975, 1000 }, sf::Vector2f{ 1600, 100 });
    std::unique_ptr<Wall> wallBorderLeft = std::make_unique<Wall>(sf::Vector2f{ 125, 600 }, sf::Vector2f{ 100, 900 });
    std::unique_ptr<Wall> wallBorderRight = std::make_unique<Wall>(sf::Vector2f{ 1800, 600 }, sf::Vector2f{ 100, 900 });

#pragma endregion

    std::vector<std::unique_ptr<Wall>> wallsList;

#pragma region WallList push_back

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
            gameManager.Menu(120.f);

            // Draw
            window.clear();
            gameManager.DrawMenu(window, shape, playButton, quitButton);
        }
        else if (gameManager.currentState == GameState::onResult)
        {
            // Update
            gameManager.Results(120.f);

            // Draw
            window.clear();
            gameManager.DrawResults(window, shape, againButton, quitButton);
        }
        
        // Destroy
    }
}