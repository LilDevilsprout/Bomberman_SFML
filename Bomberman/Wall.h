#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
class Wall
{
	public:
		Wall(sf::Vector2f position, sf::Vector2f size);
		~Wall();

		sf::RectangleShape Draw(sf::RenderWindow* window = nullptr);

		bool isDestructible;
		sf::Vector2f position;
		sf::Vector2f size;
	private:
		sf::RectangleShape thisShape;
};
