#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Wall.h"
#include "Explosion.h"
#include "Collision.h"

class Player
{
	public:
		Player();
		Player(sf::Vector2f position, float radius, sf::Color);
		~Player();

		sf::Vector2f GetPosition();
		void SetPosition(sf::Vector2f pos);
		void MovePlayer(sf::Vector2f deplacement, float dt);
		void ClampPlayer(sf::Vector2f max);

		void DoCollision(std::vector<std::unique_ptr<Wall>>& walls);
		void DoExplosionCollision(std::vector<std::unique_ptr<Explosion>>& explosion);
		void CheckCollision(enum Collision::CollisionSide side, float strength);

		//sf::CircleShape Draw();
		sf::CircleShape Draw(sf::RenderWindow* window = nullptr);

		void SetAlive(bool value);
		bool GetIsAlive();

		sf::Vector2f movingDir;
		float speed;
		float timer;
		float timeUntilBomb;
		int score;
	private:
		sf::Vector2f position;
		float radius;
		bool isAlive;
		bool canDropBomb;
		sf::CircleShape thisShape;
};