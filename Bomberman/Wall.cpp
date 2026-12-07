#include "Wall.h"

//Wall::Wall()
//	:position({ 100, 100 }), size({ 50, 50 }), isDestructible(false)
//{
//	std::cout << "Wall has been created" << std::endl;
//}

Wall::Wall(sf::Vector2f position, sf::Vector2f size)
	:position(position), size(size), isDestructible(false)
{
	std::cout << "Wall has been created" << std::endl;
}

Wall::~Wall()
{
	std::cout << "Wall has been destroyed" << std::endl;
}

void Wall::Draw(sf::RenderWindow& window)
{
	sf::RectangleShape shape;
	shape.setSize(size / 2.f);
	shape.setOrigin(size / 2.f);
	shape.setPosition(position);
	shape.setFillColor({ 165, 165, 165 , 255});
	window.draw(shape);
}