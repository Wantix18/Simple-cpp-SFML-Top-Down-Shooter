#include "Collision.h"

bool Collision::checkCollision(
    const sf::FloatRect& first,
    const sf::FloatRect& second)
{
    return first.findIntersection(second).has_value();
}
