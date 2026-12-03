#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>

class Wall
{
	public:
		Wall();
		Wall(sf::Vector2f position, sf::Vector2f size);
		~Wall();
	private:
		sf::Vector2f position;
		sf::Vector2f size;
};

