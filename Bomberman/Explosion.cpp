#include "Explosion.h"

Explosion::Explosion()
	:position({ 150.f , 150.f }), timer(0.f), timeUntilStopExplosion(1.5f), size({40, 40})
{
	std::cout << "A Explosion has been created" << std::endl;
}

Explosion::Explosion(sf::Vector2f position, sf::Vector2f size)
	:position(position), timer(0.f), timeUntilStopExplosion(1.5f), size(size)
{
	std::cout << "A Explosion has been created at " << position.x << " , " << position.y << std::endl;
}

Explosion::~Explosion()
{
	std::cout << "A Explosion has been destroyed" << std::endl;
}

sf::Vector2f Explosion::GetPosition()
{
	return position;
}

void Explosion::Draw(sf::RenderWindow& window)
{
	sf::RectangleShape shape;
	shape.setOrigin(size);
	shape.setPosition(position);
	shape.setFillColor({255,106,0,255});
	shape.setSize(size);
	window.draw(shape);

	
}