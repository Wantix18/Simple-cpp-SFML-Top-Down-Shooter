#pragma once
#include "Bullet.h"
#include <vector>

class Player
{
private:
    sf::Texture playerTexture;
    sf::Sprite playerSprite;

    sf::RectangleShape healthBar;

    int health;
    int maxHealth;
    float movementSpeed;
    float shootCooldown;
    float shootTimer;
    std::vector<Bullet> bullets;

    void handleMovement(float dt);
    void rotateTowardsMouse(sf::RenderWindow& window);

public:
    Player();

    void update(float dt, sf::RenderWindow& window);
    void render(sf::RenderTarget& target);
    void renderUI(sf::RenderTarget& target);

    void takeDamage(int damage);
    void shoot(sf::RenderWindow& window);
    std::vector<Bullet>& getBullets();

    int getHealth() const;
    int getMaxHealth() const;
    bool isDead() const;
    sf::FloatRect getBounds() const;

    sf::Vector2f mousePos;
    sf::Vector2f position;
    sf::Vector2f velocity;
};