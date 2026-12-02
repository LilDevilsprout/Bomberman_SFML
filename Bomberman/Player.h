#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>

class Player
{
	public:
		Player();
		Player(sf::Vector2f position);
		~Player();

		sf::Vector2f GetPosition();
		void MovePlayer(sf::Vector2f deplacement, float dt);
		void ClampPlayer(sf::Vector2u max);

		void Draw(sf::RenderWindow& window, sf::Vector2f size);

		void SetAlive(bool value);
		bool GetIsAlive();
	private:
		sf::Vector2f position;
		bool isAlive;
		bool canDropBomb;
		float timer;
		float timeUntilBomb;
};

