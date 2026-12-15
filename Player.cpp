#include "Player.h"
#include <cmath>

Player::Player()
    : playerTexture("Textures/Player.png"),
    playerSprite(playerTexture),
    health(10),
    maxHealth(10),
    movementSpeed(300.f),
    shootCooldown(0.25f),
    shootTimer(0.f),
    position(400.f, 300.f),
    velocity(0.f, 0.f)
{
    playerSprite.setOrigin(
        sf::Vector2f(
            playerSprite.getLocalBounds().size.x / 2.f,
            playerSprite.getLocalBounds().size.y / 2.f
        )
    );
    this->playerSprite.setScale({5.f, 5.f});
    this->playerSprite.setPosition({ 400.f, 300.f });
    this->healthBar.setFillColor(sf::Color::Red);
    this->healthBar.setSize({ static_cast<float>(health) * 20.f, 20.f });
    this->healthBar.setPosition({ 20.f, 20.f });
}

void Player::update(float dt, sf::RenderWindow& window)
{
    handleMovement(dt);
    rotateTowardsMouse(window);

    shootTimer -= dt;
    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && shootTimer <= 0.f && !isDead())
    {
        shoot(window);
        shootTimer = shootCooldown;
    }

    for (Bullet& bullet : bullets)
        bullet.update(dt);

    std::erase_if(bullets, [](const Bullet& bullet) { return bullet.isExpired(); });

	healthBar.setSize(sf::Vector2f{ static_cast<float>(health) * 20.f, 20.f });
}

void Player::render(sf::RenderTarget& target)
{
    if (!isDead())
        target.draw(playerSprite);

    for (Bullet& bullet : bullets)
        bullet.draw(target);
}

void Player::renderUI(sf::RenderTarget& target)
{
    target.draw(healthBar);
}

void Player::takeDamage(int damage)
{
    health -= damage;

    if (health < 0)
        health = 0;
}

void Player::shoot(sf::RenderWindow& window)
{
    const sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    const sf::Vector2f direction = mousePosition - playerSprite.getPosition();
    bullets.emplace_back(playerSprite.getPosition(), direction, BulletType::Player);
}

std::vector<Bullet>& Player::getBullets()
{
    return bullets;
}

int Player::getHealth() const
{
    return health;
}

int Player::getMaxHealth() const
{
    return maxHealth;
}

bool Player::isDead() const
{
    return health <= 0;
}

sf::FloatRect Player::getBounds() const
{
    return playerSprite.getGlobalBounds();
}

void Player::handleMovement(float dt)
{   
    sf::Vector2f direction(0.f, 0.f);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) direction.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) direction.y += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) direction.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) direction.x += 1.f;

    if (direction.x != 0.f || direction.y != 0.f)
    {
        direction = direction.normalized();
    }

    velocity = direction * movementSpeed;
    position += velocity * dt;

    playerSprite.setPosition(position);
}

void Player::rotateTowardsMouse(sf::RenderWindow& window)
{
    const sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    const sf::Vector2f direction = mousePosition - playerSprite.getPosition();
    const float angle = std::atan2(direction.y, direction.x);

    playerSprite.setRotation(sf::radians(angle));
}