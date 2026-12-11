#include "Explosion.h"

Explosion::Explosion()
	:position({ 150.f , 150.f }), timer(0.f), timeUntilStopExplosion(1.5f), size({40, 40}), sizeLimite(500.f), I(0)/*, wallsList(wallsList)*/
{
	std::cout << "A Explosion has been created" << std::endl;
}

Explosion::Explosion(sf::Vector2f position, sf::Vector2f size, sf::Vector2f size2/*, std::vector<std::unique_ptr<Wall>> &wallsList)*/)
	:position(position), timer(0.f), timeUntilStopExplosion(1.5f), size(size), size2(size2), sizeLimite(500.f), I(0)/*, wallsList(wallsList)*/
{

	std::cout << "A Explosion has been created at " << position.x << " , " << position.y << std::endl;
}

Explosion::~Explosion()
{
	std::cout << "A Explosion has been destroyed" << std::endl;
}

#pragma region TouchWallChecks

bool Explosion::IsTouchingWallRight(std::vector<std::unique_ptr<Wall>> &wallsList)
{
	bool result = false;
	for (int i = 0; i < wallsList.size(); i++)
	{
		if (((position.x + (size.x/2)) > (wallsList[i]->position.x - (wallsList[i]->size.x/2))) 
		&& ((position.x + (size.x/2)) < (wallsList[i]->position.x + (wallsList[i]->size.x/2))) 
		&& ((position.y + (size.y/2)) > (wallsList[i]->position.y - (wallsList[i]->size.y/2))) 
		&& ((position.y + (size.y/2)) < (wallsList[i]->position.y + (wallsList[i]->size.y/2))))
		{
			result = true;
		}

	}
	return result;
}

bool Explosion::IsTouchingWallLeft(std::vector<std::unique_ptr<Wall>> &wallsList)
{
	bool result = false;
	for (int i = 0; i < wallsList.size(); i++)
	{
		if (((position.x - (size.x/2)) > (wallsList[i]->position.x - (wallsList[i]->size.x/2))) 
		&& ((position.x - (size.x/2)) < (wallsList[i]->position.x + (wallsList[i]->size.x/2))) 
		&& ((position.y - (size.y/2)) > (wallsList[i]->position.y - (wallsList[i]->size.y/2))) 
		&& ((position.y - (size.y/2)) < (wallsList[i]->position.y + (wallsList[i]->size.y/2))))
		{
			result = true;
		}

	}
	return result;
}

bool Explosion::IsTouchingWallUp(std::vector<std::unique_ptr<Wall>> &wallsList)
{
	bool result = false;
	for (int i = 0; i < wallsList.size(); i++)
	{
		if (((position.x + (size2.x/2)) > (wallsList[i]->position.x - (wallsList[i]->size.x/2))) 
		&& ((position.x + (size2.x/2)) < (wallsList[i]->position.x + (wallsList[i]->size.x/2))) 
		&& ((position.y + (size2.y/2)) > (wallsList[i]->position.y - (wallsList[i]->size.y/2))) 
		&& ((position.y + (size2.y/2)) < (wallsList[i]->position.y + (wallsList[i]->size.y/2))))
		{
			result = true;
		}

	}
	return result;
}

bool Explosion::IsTouchingWallDown(std::vector<std::unique_ptr<Wall>> &wallsList)
{
	bool result = false;
	for (int i = 0; i < wallsList.size(); i++)
	{
		if (((position.x - (size2.x/2)) > (wallsList[i]->position.x - (wallsList[i]->size.x/2))) 
		&& ((position.x - (size2.x/2)) < (wallsList[i]->position.x + (wallsList[i]->size.x/2))) 
		&& ((position.y - (size2.y/2)) > (wallsList[i]->position.y - (wallsList[i]->size.y/2))) 
		&& ((position.y - (size2.y/2)) < (wallsList[i]->position.y + (wallsList[i]->size.y/2))))
		{
			result = true;
		}

	}
	return result;
}
#pragma endregion

sf::Vector2f Explosion::GetPosition()
{
	return position;
}

void Explosion::Draw(sf::RenderWindow& window, std::vector<std::unique_ptr<Wall>> &wallsList)
{
	if(I < sizeLimite)
	{
		if (size.x <= sizeLimite && IsTouchingWallRight(wallsList) == false && IsTouchingWallRight(wallsList) == false)
		{
			size.x += I;
		}
		if(size2.y <= sizeLimite&& IsTouchingWallUp(wallsList) == false && IsTouchingWallDown(wallsList) == false)
		{
			size2.y += I;
		}
		std::cout << size.x << "," << size.y << std::endl;
		std::cout << I << std::endl;
		I += 0.4f;
	}
	else
	{
		I = 0;
	}

	sf::RectangleShape shape;
	shape.setOrigin(size);
	shape.setPosition(position + size/2.f);
	shape.setFillColor({255,106,0,255});
	shape.setSize(size);
	window.draw(shape);

	sf::RectangleShape shape2;
	shape2.setOrigin(size2);
	shape2.setPosition(position + size2/2.f);
	shape2.setFillColor({255,106,0,255});
	shape2.setSize(size2);
	window.draw(shape2);

	
}