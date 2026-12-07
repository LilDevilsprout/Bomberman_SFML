#include "Wall.h"

Wall::Wall(sf::Vector2f position, sf::Vector2f size)
	:position(position), size(size), isDestructible(false)
{
	thisShape.setOrigin(size / 2.f);
	thisShape.setSize(size);
	thisShape.setPosition(position);
	thisShape.setFillColor(sf::Color(150, 150, 150));

	std::cout << "Wall has been created" << std::endl;
}

Wall::~Wall()
{
	std::cout << "Wall has been destroyed" << std::endl;
}

sf::RectangleShape Wall::Draw(sf::RenderWindow* window)
{
	thisShape.setPosition(position);
	if (window != nullptr)
	{
		window->draw(thisShape);
	}
	return thisShape;
}