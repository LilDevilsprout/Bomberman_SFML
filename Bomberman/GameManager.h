#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Player.h"
#include "Bomb.h"
#include "Explosion.h"
#include "Wall.h"

enum class GameState
{
	onMenu,
	isPlaying,
	onResult
};

class GameManager
{
	public:
		GameManager(float timer, Player player1, Player player2, std::vector<std::unique_ptr<Wall>> &wallsList, float WINDOW_HEIGHT, float WINDOW_WIDTH );
		void Draw(sf::RenderWindow& window, sf::RectangleShape& shape);
		void Update(float deltaTime);
		void Menu(float timer);
		void Results(float timer);
		void DrawMenu(sf::RenderWindow& window, sf::RectangleShape& shape, sf::RectangleShape& playButton, sf::RectangleShape& quitButton);
		void DrawResults(sf::RenderWindow& window, sf::RectangleShape& shape, sf::RectangleShape& againButton, sf::RectangleShape& quitButton);
		GameState currentState;
	private:
		float timer;
		std::vector<std::unique_ptr<Wall>> wallsList;
		std::vector<Player> playersList;
		std::vector<std::unique_ptr<Bomb>> bombsList;
		std::vector<std::unique_ptr<Explosion>> explosionList;
		sf::Font font;
		sf::Text timerText = sf::Text (font, "");
		sf::Text player1ScoreText = sf::Text(font, "");
		sf::Text player2ScoreText = sf::Text(font, "");
		Player player1;
		Player player2;
		Bomb bomb;
		Explosion explosion;
		float WINDOW_HEIGHT;
		float WINDOW_WIDTH;
		sf::Text titleText = sf::Text(font, "");
};