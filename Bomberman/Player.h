#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Wall.h"
#include "Collision.h"

class Player
{
	public:
		Player();
		Player(sf::Vector2f position, float radius);
		~Player();

		sf::Vector2f GetPosition();
		void MovePlayer(sf::Vector2f deplacement, float dt, std::vector<Wall>& walls);
		void ClampPlayer(sf::Vector2f max);

		void DoCollision(std::vector<Wall>& walls);
		void CheckCollision(enum Collision::CollisionSide side, float strength);

		//sf::CircleShape Draw();
		sf::CircleShape Draw(sf::RenderWindow* window = nullptr);

		void SetAlive(bool value);
		bool GetIsAlive();

		sf::Vector2f movingDir;
		float speed;
	private:
		sf::Vector2f position;
		float radius;
		bool isAlive;
		bool canDropBomb;
		float timer;
		float timeUntilBomb;
		sf::CircleShape thisShape;
};