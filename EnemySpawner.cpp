#include "EnemySpawner.h"
#include <cstdlib>
#include <ctime>

EnemySpawner::EnemySpawner()
	: spawnCooldown(5.f),
	spawnTimer(0.f)
{
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void EnemySpawner::spawnEnemy(sf::Vector2u windowSize)
{
	const float x = static_cast<float>(std::rand() % windowSize.x);
	const float y = static_cast<float>(std::rand() % windowSize.y);
	enemies.push_back(std::make_unique<Enemy>(sf::Vector2f(x, y)));
}

void EnemySpawner::update(float dt, sf::Vector2f playerPosition, sf::Vector2u windowSize, bool playerAlive)
{
	spawnTimer += dt;
	if (spawnTimer >= spawnCooldown && playerAlive)
	{
		spawnTimer = 0.f;
		spawnEnemy(windowSize);
	}

	for (const auto& enemy : enemies)
		enemy->update(dt, playerPosition);

	removeDeadEnemies();
}

void EnemySpawner::draw(sf::RenderTarget& target)
{
	for (const auto& enemy : enemies)
		enemy->draw(target);
}

void EnemySpawner::removeDeadEnemies()
{
	std::erase_if(enemies, [](const auto& enemy) { return enemy->isDead(); });
}

std::vector<std::unique_ptr<Enemy>>& EnemySpawner::getEnemies()
{
	return enemies;
}
