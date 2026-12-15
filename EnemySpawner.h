#pragma once
#include "Enemy.h"
#include <memory>
#include <vector>

class EnemySpawner
{
private:
    std::vector<std::unique_ptr<Enemy>> enemies;

    float spawnCooldown;
    float spawnTimer;

public:
    EnemySpawner();

    void spawnEnemy(sf::Vector2u windowSize);
    void update(float dt, sf::Vector2f playerPosition, sf::Vector2u windowSize, bool playerAlive);
    void draw(sf::RenderTarget& target);

    void removeDeadEnemies();

    std::vector<std::unique_ptr<Enemy>>& getEnemies();
};