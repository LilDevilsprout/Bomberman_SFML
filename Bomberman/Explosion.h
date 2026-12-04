#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
class Explosion
{
    public:
		Explosion();
		Explosion(sf::Vector2f position, sf::Vector2f size);
		~Explosion();
	private:
		sf::Vector2f position;
		sf::Vector2f size;
		float timer;
		float timeUntilStopExplosion;
};

