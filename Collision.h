#pragma once
#include "Game.h"

class Collision
{
public:
    static bool checkCollision(
        const sf::FloatRect& first,
        const sf::FloatRect& second
    );
};
