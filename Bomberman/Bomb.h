#pragma once
#include <iostream>
#include <vector>
#include <SFML/Graphics.hpp>

class Bomb
{
	public:
		Bomb();
		Bomb(sf::Vector2f position, sf::Vector2f size, float RadiusSize);
		~Bomb();
		sf::Vector2f GetPosition();
		void Draw(sf::RenderWindow& window);
		float timer;
		float timeUntilExplode;
	private:
		sf::Vector2f position;
		sf::Vector2f size;
		float radiusSize;
};

