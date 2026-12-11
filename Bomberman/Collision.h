#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>

class Collision
{
	public:
		Collision();
		~Collision();
		
		enum class CollisionSide {
			None,
			Top,
			Bottom,
			Left,
			Right
		};

		static float sdRoundBox(sf::Vector2f center, sf::Vector2f size, float rayon);
		static float sdRoundBoxExplo(sf::Vector2f center, sf::Vector2f size, float rayon);
		static CollisionSide checkCircleRectCollision(const sf::CircleShape& circle, const sf::RectangleShape& rect, sf::CircleShape* debug = nullptr);
};


