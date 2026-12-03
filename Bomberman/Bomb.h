#pragma once
#include <iostream>
#include <vector>
class Bomb
{
	public:
		Bomb();
		Bomb(sf::Vector2f position, sf::Vector2f size);
		~Bomb();
	private:
		sf::Vector2f position;
		sf::Vector2f size;
		float timer;
		float timeUntilBomb;
		

};

