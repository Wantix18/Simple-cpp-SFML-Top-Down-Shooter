#include "Bullet.h"

Bullet::Bullet(sf::Vector2f position, sf::Vector2f direction, BulletType type)
    : direction(direction),
    movementSpeed(500.f),
    damage(10.f),
    lifetime(5.f),
    type(type)
{
    shape.setRadius(5.f);
    shape.setFillColor(type == BulletType::Player
        ? sf::Color::Green
        : sf::Color::Red);

    shape.setOrigin({ 5.f, 5.f });
    shape.setPosition(position);

    // Normalize direction
    float length = std::sqrt(
        direction.x * direction.x +
        direction.y * direction.y
    );

    if (length != 0.f)
        this->direction /= length;
}

void Bullet::update(float dt)
{
    shape.move(direction * movementSpeed * dt);
    lifetime -= dt;
}

void Bullet::draw(sf::RenderTarget& target)
{
    target.draw(shape);
}

sf::FloatRect Bullet::getBounds() const
{
    return shape.getGlobalBounds();
}

float Bullet::getDamage() const
{
    return damage;
}

BulletType Bullet::getType() const
{
    return type;
}

bool Bullet::isExpired() const
{
    return lifetime <= 0.f;
}