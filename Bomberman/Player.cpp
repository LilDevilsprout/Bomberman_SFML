#include "Player.h"

Player::Player()
	:position({ 150.f , 150.f }), isAlive(true), canDropBomb(true), timer(0.f), timeUntilBomb(1.5f), size({100, 200}), speed(500)
{
	std::cout << "Player has been created" << std::endl;
}

Player::Player(sf::Vector2f position, sf::Vector2f size)
	:position(position), isAlive(true), canDropBomb(true), timer(0.f), timeUntilBomb(1.5f), size(size), speed(500)
{
	std::cout << "Player has been created at " << position.x << " , " << position.y << std::endl;
}

Player::~Player()
{
	std::cout << "Player has been destroyed" << std::endl;
}

sf::Vector2f Player::GetPosition()
{
	return position;
}

void Player::MovePlayer(sf::Vector2f deplacement, float dt)
{
	position += deplacement * dt;
}

void Player::ClampPlayer(sf::Vector2f max)
{
	if (position.x < 0 + (size.x / 2))
	{
		position.x = 0 + (size.x / 2);
	}
	else if (position.x > max.x)
	{
		position.x = max.x;
	}

	if (position.y < 0 + (size.y / 2))
	{			 
		position.y = 0 + (size.y / 2);
	}
	else if (position.y > max.y)
	{
		position.y = max.y;
	}
}

void Player::Draw(sf::RenderWindow& window)
{
	sf::RectangleShape shape;
	shape.setSize(size / 2.f);
	shape.setOrigin(size / 2.f);
	shape.setPosition(position);
	shape.setFillColor(sf::Color::Blue); // maybe change color to a variable of Player
	window.draw(shape);
}

void Player::SetAlive(bool value)
{
	isAlive = value;
}

bool Player::GetIsAlive()
{
	return isAlive;
}
