#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
class Explosion
{
    public:
		Explosion();
		Explosion(sf::Vector2f position, sf::Vector2f size, sf::Vector2f size2);
		~Explosion();
		sf::Vector2f GetPosition();
		void Draw(sf::RenderWindow& window);
		float timer;
		float timeUntilStopExplosion;
		sf::Vector2f position;
		sf::Vector2f size;
		sf::Vector2f size2;
	private:
		


};

