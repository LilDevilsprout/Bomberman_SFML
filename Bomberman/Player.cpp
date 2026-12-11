#include "Player.h"

Player::Player()
	:position({ 150.f , 150.f }), isAlive(true), canDropBomb(true), timer(0.f), timeUntilBomb(0.5f), radius(150), speed(500), score(0)
{
	thisShape.setOrigin({ radius, radius });
	thisShape.setRadius(radius);
	thisShape.setFillColor(sf::Color::Blue);
	thisShape.setPosition(position);

	std::cout << "Player has been created" << std::endl;
}

Player::Player(sf::Vector2f position, float radius, sf::Color color)
	:position(position), isAlive(true), canDropBomb(true), timer(0.f), timeUntilBomb(0.90f), radius(radius), speed(500), score(0)
{
	thisShape.setOrigin({ radius, radius });
	thisShape.setRadius(radius);
	thisShape.setFillColor(color);
	thisShape.setPosition(position);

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

void Player::SetPosition(sf::Vector2f pos)
{
	position = pos;
}

void Player::MovePlayer(sf::Vector2f deplacement, float dt)
{
	position += deplacement * dt;
}

void Player::ClampPlayer(sf::Vector2f max)
{
	if (position.x < 0 + radius)
	{
		position.x = 0 + radius;
	}
	else if (position.x > max.x)
	{
		position.x = max.x;
	}

	if (position.y < 0 + radius)
	{			 
		position.y = 0 + radius;
	}
	else if (position.y > max.y)
	{
		position.y = max.y;
	}
}

void Player::DoCollision(std::vector<std::unique_ptr<Wall>>& walls)
{
	for (std::unique_ptr<Wall>& wall : walls)
	{
		Collision::sdRoundBox;
		Collision::CollisionSide side = Collision::checkCircleRectCollision(Draw(), wall->Draw());
		float strength = Collision::sdRoundBox(position - wall->position, wall->size, Draw().getRadius());
		CheckCollision(side, strength);
	}
}

void Player::DoExplosionCollision(std::vector<std::unique_ptr<Explosion>>& explosions)
{
	for (std::unique_ptr<Explosion>& explosion : explosions)
	{
		Collision::sdRoundBoxExplo;
		// Collision::CollisionSide side = Collision::checkCircleRectCollision(Draw(), explosion->Draw());
		float strength = Collision::sdRoundBoxExplo(position - explosion->position, explosion->size, Draw().getRadius());
		float strength2 = Collision::sdRoundBoxExplo(position - explosion->position, explosion->size2, Draw().getRadius());
		float strength3 = Collision::sdRoundBoxExplo(position - explosion->position, explosion->size3, Draw().getRadius());
		float strength4 = Collision::sdRoundBoxExplo(position - explosion->position, explosion->size4, Draw().getRadius());
		// CheckCollision(side, strength);
		if (strength <= 0 || strength2 <= 0 || strength3 <= 0 || strength4 <= 0)
		{
			isAlive = false;
			// std::cout<< "je meurt"<< std::endl;
		}
	}
}

void Player::CheckCollision(enum Collision::CollisionSide side, float strength)
{
	switch (side)
	{
	case Collision::CollisionSide::None:
		break;
	case Collision::CollisionSide::Top:
		movingDir.y += strength * speed * 2;
		break;
	case Collision::CollisionSide::Bottom:
		movingDir.y -= strength * speed * 2;
		break;
	case Collision::CollisionSide::Left:
		movingDir.x += strength * speed * 2;
		break;
	case Collision::CollisionSide::Right:
		movingDir.x -= strength * speed * 2;
		break;
	default:
		break;
	}
}

sf::CircleShape Player::Draw(sf::RenderWindow* window)
{
	thisShape.setPosition(position);

	if (window != nullptr)
	{
		window->draw(thisShape);
	}
	return thisShape;
}

void Player::SetAlive(bool value)
{
	isAlive = value;
}

bool Player::GetIsAlive()
{
	return isAlive;
}
