#pragma once
#include "Game.h"

enum class BulletType
{
    Player,
    Enemy
};

class Bullet
{
private:
    sf::CircleShape shape;

    sf::Vector2f direction;
    float movementSpeed;
    float damage;
    float lifetime;
    BulletType type;

public:
    Bullet(sf::Vector2f position, sf::Vector2f direction, BulletType type);

    void update(float dt);
    void draw(sf::RenderTarget& target);

    sf::FloatRect getBounds() const;

    float getDamage() const;
    BulletType getType() const;
    bool isExpired() const;
};