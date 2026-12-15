#pragma once
#include "Game.h"

class Enemy
{
private:
    sf::Texture enemyTexture;
    sf::Sprite enemySprite;

    int health;
    int maxHealth;
    float movementSpeed;

    void moveTowardsPlayer(sf::Vector2f playerPosition, float dt);
    void rotateTowardsPlayer(sf::Vector2f playerPosition);

public:
    explicit Enemy(sf::Vector2f position);

    void update(float dt, sf::Vector2f playerPosition);
    void draw(sf::RenderTarget& target);

    void takeDamage(int damage);

    int getHealth() const;
    int getMaxHealth() const;
    bool isDead() const;

    sf::Vector2f getPosition() const;
    sf::FloatRect getBounds() const;
};