#include <SFML/Graphics.hpp>
#include <vector>
#include <windows.h>

#include "Player.h"
#include "Bomb.h"
#include "Explosion.h"
#include "Wall.h"

#define WINDOW_HEIGHT 1080
#define WINDOW_WIDTH 1920

namespace // define Update, Draw and Destroy in here it'll be cleaner
{
    /*
    Walls list
    Players list*/
    float timer = 120.f;

    Player player1{ sf::Vector2f { 500, 500} , sf::Vector2f { 100, 200 } };
    Player player2{ sf::Vector2f{ 600, 500 } , sf::Vector2f{ 100, 200 } };

    std::vector<Wall> wallsList;
    std::vector<Player> playersList{player1, player2};

    std::string getAppPath()
    {
        char cExeFilePath[256];
        GetModuleFileNameA(NULL, cExeFilePath, 256);
        std::string exeFilePath = cExeFilePath;
        int exeNamePos = exeFilePath.find_last_of("\\/");
        std::string appPath = exeFilePath.substr(0, exeNamePos + 1);
        return appPath;
    }

    std::string getAssetsPath()
    {
        std::string appPath = getAppPath();
        std::string assetsPath = appPath + "Assets\\";
        return assetsPath;
    }

    void Update(float deltaTime)
    {
        timer -= deltaTime;

        player1.movingDir = sf::Vector2f{ 0 , 0 };

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        {
            player1.movingDir.y = -1.f;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        {
            player1.movingDir.y = 1.f;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        {
            player1.movingDir.x = -1.f;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        {
            player1.movingDir.x = 1.f;
        }

        if (player1.movingDir.x != 0 && player1.movingDir.y != 0)
        {
            float magnitude = std::sqrt(player1.movingDir.x * player1.movingDir.x + player1.movingDir.y * player1.movingDir.y);
            player1.movingDir.x /= magnitude;
            player1.movingDir.y /= magnitude;
        }
        player1.movingDir.x *= player1.speed;
        player1.movingDir.y *= player1.speed;

        player1.MovePlayer(player1.movingDir, deltaTime);
        player1.ClampPlayer({ WINDOW_WIDTH, WINDOW_HEIGHT });
        
        /////////////////////////////////////////////////////////////

        player2.movingDir = sf::Vector2f{ 0 , 0 };

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::O))
        {
            player2.movingDir.y = -1.f;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L))
        {
            player2.movingDir.y = 1.f;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::K))
        {
            player2.movingDir.x = -1.f;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::M))
        {
            player2.movingDir.x = 1.f;
        }

        if (player2.movingDir.x != 0 && player2.movingDir.y != 0)
        {
            float magnitude = std::sqrt(player2.movingDir.x * player2.movingDir.x + player2.movingDir.y * player2.movingDir.y);
            player2.movingDir.x /= magnitude;
            player2.movingDir.y /= magnitude;
        }
        player2.movingDir.x *= player2.speed;
        player2.movingDir.y *= player2.speed;

        player2.MovePlayer(player2.movingDir, deltaTime);
        player2.ClampPlayer({ WINDOW_WIDTH, WINDOW_HEIGHT });
        
    }
}

int main()
{

    sf::RenderWindow window(sf::VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }), "BomberGuys!");
    sf::RectangleShape shape(sf::Vector2f { WINDOW_WIDTH, WINDOW_HEIGHT });
    shape.setFillColor(sf::Color(100, 255, 100));

    sf::Clock clock;
    sf::Font font;
    font.openFromFile(getAssetsPath() + "arial.ttf");
    sf::Text timerText(font);
    timerText.setPosition({ WINDOW_WIDTH / 2 - 25 ,5});
    timerText.setStyle(sf::Text::Bold);
    timerText.setCharacterSize(50);
    timerText.setFillColor(sf::Color::Black);

    sf::Text player1ScoreText(font);
    player1ScoreText.setPosition({ WINDOW_WIDTH / 6 ,5 });
    player1ScoreText.setStyle(sf::Text::Bold);
    player1ScoreText.setCharacterSize(50);
    player1ScoreText.setFillColor(sf::Color::Black);

    sf::Text player2ScoreText(font);
    player2ScoreText.setPosition({ WINDOW_WIDTH / 6 * 4.25 ,5 });
    player2ScoreText.setStyle(sf::Text::Bold);
    player2ScoreText.setCharacterSize(50);
    player2ScoreText.setFillColor(sf::Color::Black);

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
        timerText.setString(std::to_string(int(timer)));
        player1ScoreText.setString("Player 1 : 0" /* + std::to_string(int(player1.score))*/);
        player2ScoreText.setString("Player 2 : 0" /* + std::to_string(int(player2.score))*/);


        // Draw
        window.clear();
        window.draw(shape);
        window.draw(timerText);
        window.draw(player1ScoreText);
        window.draw(player2ScoreText);
        player1.Draw(window);
        player2.Draw(window);
        window.display();

        // Destroy
    }
}