#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>

class Wall
{
	public:
		Wall();
		Wall(sf::Vector2f position, sf::Vector2f size);
		~Wall();

		sf::RectangleShape Draw(sf::RenderWindow* window = nullptr);

		bool isDestructible;
		sf::Vector2f position;
		sf::Vector2f size;
	private:
		sf::RectangleShape thisShape;
};

