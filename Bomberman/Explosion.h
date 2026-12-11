#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Wall.h"
class Explosion
{
    public:
		Explosion();
		Explosion(sf::Vector2f position, sf::Vector2f size, sf::Vector2f size2, sf::Vector2f size3, sf::Vector2f size4/*, std::vector<std::unique_ptr<Wall>> &wallsList)*/);
		~Explosion();
		bool IsTouchingWallRight(std::vector<std::unique_ptr<Wall>> &wallsList);
		bool IsTouchingWallLeft(std::vector<std::unique_ptr<Wall>> &wallsList);
		bool IsTouchingWallUp(std::vector<std::unique_ptr<Wall>> &wallsList);
		bool IsTouchingWallDown(std::vector<std::unique_ptr<Wall>> &wallsList);
		sf::Vector2f GetPosition();
		void Draw(sf::RenderWindow& window, std::vector<std::unique_ptr<Wall>> &wallsList);
		float timer;
		float timeUntilStopExplosion;
		// std::vector<std::unique_ptr<Wall>> wallsList;
		sf::Vector2f position;
		sf::Vector2f size;
		sf::Vector2f size2;
		sf::Vector2f size3;
		sf::Vector2f size4;



		float sizeLimite;
		float sizeLimite2;
		float I;
	private:
		


};

