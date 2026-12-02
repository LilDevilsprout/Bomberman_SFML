#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>

class Player
{
	public:
		Player();
		~Player();
	private:
		sf::Vector2f Position;
		bool isAlive;
		bool canDropBomb;
		float timer;
		float timeUntilBomb;
};

