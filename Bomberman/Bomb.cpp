#include "Bomb.h"

Bomb::Bomb()
	:position({ 150.f , 150.f }), timer(0.f), timeUntilExplode(1.5f), size({40, 40}), radiusSize(30.f)
{
	std::cout << "A bomb has been created" << std::endl;
}

Bomb::Bomb(sf::Vector2f position, sf::Vector2f size, float radiusSize)
	:position(position), timer(0.f), timeUntilExplode(1.5f), size(size), radiusSize(radiusSize)
{
	std::cout << "A bomb has been created at " << position.x << " , " << position.y << std::endl;
}

Bomb::~Bomb()
{
	std::cout << "A bomb has been destroyed" << std::endl;
}

sf::Vector2f Bomb::GetPosition()
{
	return position;
}

void Bomb::Draw(sf::RenderWindow& window)
{
	sf::CircleShape shape;
	shape.setRadius(radiusSize);
	shape.setOrigin(size);
	shape.setPosition(position);
	shape.setFillColor({168,0,0,255});
	window.draw(shape);
	
}