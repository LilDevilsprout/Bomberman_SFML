#include "Explosion.h"

Explosion::Explosion()
	:position({ 150.f , 150.f }), timer(0.f), timeUntilStopExplosion(1.5f), size({40, 40}), sizeLimite(250.f)/*, wallsList(wallsList)*/
{
	std::cout << "A Explosion has been created" << std::endl;
}

Explosion::Explosion(sf::Vector2f position, sf::Vector2f size, sf::Vector2f size2, sf::Vector2f size3, sf::Vector2f size4/*, std::vector<std::unique_ptr<Wall>> &wallsList)*/)
	:position(position), timer(0.f), timeUntilStopExplosion(1.5f), size(size), size2(size2), size3(size3), size4(size4), sizeLimite(250.f),sizeLimite2(-250.f)/*, wallsList(wallsList)*/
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
		if (((position.x + (size.x)) > (wallsList[i]->position.x - (wallsList[i]->size.x/2))) 
		&& ((position.x + (size.x)) < (wallsList[i]->position.x + (wallsList[i]->size.x/2))) 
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
		if (((position.x - (size3.x)) > (wallsList[i]->position.x - (wallsList[i]->size.x/2))) 
		&& ((position.x - (size3.x)) < (wallsList[i]->position.x + (wallsList[i]->size.x/2))) 
		&& ((position.y + (size3.y/2)) > (wallsList[i]->position.y - (wallsList[i]->size.y/2))) 
		&& ((position.y + (size3.y/2)) < (wallsList[i]->position.y + (wallsList[i]->size.y/2))))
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
		&& ((position.y - (size2.y)) > (wallsList[i]->position.y - (wallsList[i]->size.y/2))) 
		&& ((position.y - (size2.y)) < (wallsList[i]->position.y + (wallsList[i]->size.y/2))))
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
		if (((position.x + (size4.x/2)) > (wallsList[i]->position.x - (wallsList[i]->size.x/2))) 
		&& ((position.x + (size4.x/2)) < (wallsList[i]->position.x + (wallsList[i]->size.x/2))) 
		&& ((position.y + (size4.y)) > (wallsList[i]->position.y - (wallsList[i]->size.y/2))) 
		&& ((position.y + (size4.y)) < (wallsList[i]->position.y + (wallsList[i]->size.y/2))))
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
	for(int i = 0; i < sizeLimite ; i++)
	{
		if (size.x <= sizeLimite && IsTouchingWallRight(wallsList) == false )
		{
			size.x += 1.f;
		}
		if(size2.y <= sizeLimite && IsTouchingWallUp(wallsList) == false)
		{
			size2.y += 1.f;
		}
		if (size3.x <= sizeLimite && IsTouchingWallLeft(wallsList) == false)
		{
			size3.x += 1.f;
		}
		if(size4.y <= sizeLimite && IsTouchingWallDown(wallsList) == false)
		{
			size4.y += 1.f;
		}

	}

	//Right
	sf::RectangleShape shape;
	shape.setOrigin(size);
	shape.setPosition(position + sf::Vector2{size.x, size.y/2.f});
	shape.setFillColor({222,70,0,255});
	shape.setSize(size);
	window.draw(shape);

	//Up
	sf::RectangleShape shape2;
	shape2.setOrigin(size2);
	shape2.setPosition(position - sf::Vector2{size2.x/2.f, size2.y});
	shape2.setRotation(sf::degrees(180.f));
	shape2.setFillColor({222,70,0,255});
	shape2.setSize(size2);
	window.draw(shape2);

	//Left
	sf::RectangleShape shape3;
	shape3.setOrigin(size3);
	shape3.setPosition(position - sf::Vector2{size3.x, size3.y/2.f});
	shape3.setRotation(sf::degrees(180.f));
	shape3.setFillColor({222,70,0,255});
	shape3.setSize(size3);
	window.draw(shape3);

	//Down
	sf::RectangleShape shape4;
	shape4.setOrigin(size4);
	shape4.setPosition(position + sf::Vector2{size4.x/2.f, size4.y});
	shape4.setFillColor({222,70,0,255});
	shape4.setSize(size4);
	window.draw(shape4);
	
	std::cout << size2.x << "," << size2.y << std::endl;
	
	std::cout << IsTouchingWallUp(wallsList) << std::endl;
}