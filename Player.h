#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>

class Player
{
	public:
		Player();
		Player(sf::Vector2f position, sf::Vector2f size);
		~Player();

		sf::Vector2f GetPosition();
		void MovePlayer(sf::Vector2f deplacement, float dt);
		void ClampPlayer(sf::Vector2f max);

		void Draw(sf::RenderWindow& window);

		void SetAlive(bool value);
		bool GetIsAlive();

		sf::Vector2f movingDir;
		float speed;
	private:
		sf::Vector2f position;
		sf::Vector2f size;
		bool isAlive;
		bool canDropBomb;
		float timer;
		float timeUntilBomb;
};

