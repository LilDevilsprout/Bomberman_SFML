#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
class Wall
{
	public:
		//Wall();
		Wall(sf::Vector2f position, sf::Vector2f size);
		~Wall();

		void Draw(sf::RenderWindow& window);

		bool isDestructible;
	private:
		sf::Vector2f position;
		sf::Vector2f size;
};