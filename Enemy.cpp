#include "Enemy.h"
#include <cmath>

Enemy::Enemy(sf::Vector2f position)
    : enemyTexture("Textures/Enemy.png"),
    enemySprite(enemyTexture),
    health(100),
    maxHealth(100),
    movementSpeed(150.f)
{
    enemySprite.setOrigin({
        enemySprite.getLocalBounds().size.x / 2.f,
        enemySprite.getLocalBounds().size.y / 2.f
        });
    enemySprite.setPosition(position);
    enemySprite.setScale({4.f, 4.f});
}

void Enemy::update(float dt, sf::Vector2f playerPosition)
{
    moveTowardsPlayer(playerPosition, dt);
    rotateTowardsPlayer(playerPosition);
}

void Enemy::moveTowardsPlayer(sf::Vector2f playerPosition, float dt)
{
    sf::Vector2f direction = playerPosition - enemySprite.getPosition();

    float length = std::sqrt(
        direction.x * direction.x +
        direction.y * direction.y
    );

    if (length != 0.f)
    {
        direction /= length;
        enemySprite.move(direction * movementSpeed * dt);
    }
}

void Enemy::rotateTowardsPlayer(sf::Vector2f playerPosition)
{
    const sf::Vector2f direction = playerPosition - enemySprite.getPosition();
    const float angle = std::atan2(direction.y, direction.x);

    enemySprite.setRotation(sf::radians(angle));
}

void Enemy::draw(sf::RenderTarget& target)
{
    target.draw(enemySprite);
}

void Enemy::takeDamage(int damage)
{
    health -= damage;

    if (health < 0)
        health = 0;
}

int Enemy::getHealth() const
{
    return health;
}

int Enemy::getMaxHealth() const
{
    return maxHealth;
}

bool Enemy::isDead() const
{
    return health <= 0;
}

sf::Vector2f Enemy::getPosition() const
{
    return enemySprite.getPosition();
}

sf::FloatRect Enemy::getBounds() const
{
    return enemySprite.getGlobalBounds();
}