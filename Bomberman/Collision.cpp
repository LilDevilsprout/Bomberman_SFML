#include "Collision.h"


Collision::Collision()
{
}

Collision::~Collision()
{
}

float Collision::sdRoundBox(sf::Vector2f center, sf::Vector2f size, float rayon)
{
	sf::Vector2f q;
	q.x = abs(center.x) - (size.x / 2);
	q.y = abs(center.y) - (size.y / 2);

	float distance = fmin(fmax(q.x, q.y), 0.0f) + std::hypotf(fmax(q.x, 0.0f), fmax(q.y, 0.0f)) - rayon;
	return distance;
}
float Collision::sdRoundBoxExplo(sf::Vector2f center, sf::Vector2f size, float rayon)
{
	sf::Vector2f q;
	q.x = abs(center.x) - (size.x );
	q.y = abs(center.y) - (size.y );

	float distance = fmin(fmax(q.x, q.y), 0.0f) + std::hypotf(fmax(q.x, 0.0f), fmax(q.y, 0.0f)) - rayon;
	return distance;
}

Collision::CollisionSide Collision::checkCircleRectCollision(const sf::CircleShape& circle, const sf::RectangleShape& rect, sf::CircleShape* debug) {
	// 1. Get world bounds and circle center
	// sf::FloatRect rectBounds = rect.getGlobalBounds();
	// float radius = circle.getRadius();

	// Note: If you set circle.setOrigin(radius, radius), use:
	// sf::Vector2f circleCenter = circle.getPosition();
	 
	// 2. Clamp the circle's center to the rectangle's edges to find the closest 
	// float closestX = std::clamp(circleCenter.x, rectBounds.position.x, rectBounds.position.x + rectBounds.size.x);
	// float closestY = std::clamp(circleCenter.y, rectBounds.position.y, rectBounds.position.y + rectBounds.size.y);
	float closestX = std::clamp(circle.getPosition().x, rect.getPosition().x - (rect.getSize().x / 2), rect.getPosition().x + (rect.getSize().x / 2));
	float closestY = std::clamp(circle.getPosition().y, rect.getPosition().y - (rect.getSize().y / 2), rect.getPosition().y + (rect.getSize().y / 2));
	
	if (debug != nullptr)
	{
		debug->setPosition({ closestX, closestY });
	}

	// 3. Calculate distance vector from closest point to circle center
	float dx = circle.getPosition().x - closestX;
	float dy = circle.getPosition().y - closestY;
	float distanceSquared = (dx * dx) + (dy * dy);

	// 4. Check if collision occurred
	if (distanceSquared > (circle.getRadius() * circle.getRadius())) {
		return CollisionSide::None;
	}

	// 5. Determine the side by comparing the X and Y displacement
	if (std::abs(dx) > std::abs(dy)) {
		return (dx > 0) ? CollisionSide::Right : CollisionSide::Left;
	}
	else {
		return (dy > 0) ? CollisionSide::Bottom : CollisionSide::Top;
	}
}