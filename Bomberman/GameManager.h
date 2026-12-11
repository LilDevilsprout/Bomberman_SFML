#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Player.h"
#include "Bomb.h"
#include "Explosion.h"
#include "Wall.h"
#include "ScreenFade.h"
#include "ScreenFlash.h"
#include "FilesManager.h"
#include "SoundManager.h"

enum class GameState
{
	onMenu,
	isPlaying,
	onRename,
	onResult,
};

class GameManager
{
	public:
		GameManager(float timer, Player player1, Player player2, std::vector<std::unique_ptr<Wall>> &wallsList, float WINDOW_HEIGHT, float WINDOW_WIDTH );
		void Draw(sf::RenderWindow& window, sf::RectangleShape& shape);
		void Update(float deltaTime);
		void UpdateMenu(float deltaTime, sf::RenderWindow & window, float timer);
		void Results(sf::RenderWindow& window, float timer);
		void DrawMenu(sf::RenderWindow& window, sf::RectangleShape& shape);
		void DrawResults(sf::RenderWindow& window, sf::RectangleShape& shape);
		void UpdateRename(float deltaTime, sf::Event::TextEntered& text);
		void DrawRename(sf::RenderWindow& window, sf::RectangleShape& shape);
		void RespawnPlayerAtRandomPos(Player& dead, Player& alive);
		GameState currentState;
		
	private:
		float timer;
		std::vector<std::unique_ptr<Wall>> wallsList;
		std::vector<Player> playersList;
		std::vector<std::unique_ptr<Bomb>> bombsList;
		std::vector<std::unique_ptr<Explosion>> explosionList;
		std::vector<sf::Vector2f> positions;
		sf::Font font;
		sf::Font Titlefont;
		sf::Text timerText = sf::Text (font, "");
		sf::Text player1ScoreText = sf::Text(font, "");
		sf::Text player2ScoreText = sf::Text(font, "");
		sf::Text titleText = sf::Text(Titlefont, "");
		sf::Text playText = sf::Text(font, "");
		sf::Text quitText = sf::Text(font, "");
		sf::RectangleShape playButton;
		sf::RectangleShape quitButton;
		sf::RectangleShape grass;
		Player player1;
		Player player2;
		Bomb bomb;
		Explosion explosion;
		FilesManager filesManager;
		SoundManager soundManager;
		std::string scorePath;
		sf::Text bestScoreText = sf::Text(font, "");
		sf::Text credits = sf::Text(font, "");
		std::string strName;
		sf::Text newName = sf::Text(font, "");
		float timerBackspace;
		float cooldownBackspace;

		float WINDOW_HEIGHT;
		float WINDOW_WIDTH;
};