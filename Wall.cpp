#include "Wall.h"

Wall::Wall()
	:position({100, 100}), size({50, 50})
{
	std::cout << "Wall has been created" << std::endl;
}

Wall::Wall(sf::Vector2f position, sf::Vector2f size)
	:position(position), size(size)
{
	std::cout << "Wall has been created" << std::endl;
}

Wall::~Wall()
{
	std::cout << "Wall has been destroyed" << std::endl;
}
