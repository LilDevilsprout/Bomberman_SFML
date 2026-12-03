#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>

class Wall
{
	public:
		Wall();
		Wall(sf::Vector2f position, sf::Vector2f size);
		~Wall();

		bool isDestructible;
	private:
		sf::Vector2f position;
		sf::Vector2f size;
};

