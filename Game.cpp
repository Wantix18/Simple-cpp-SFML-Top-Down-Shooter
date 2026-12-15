#include "Game.h"
#include "Player.h"
#include "EnemySpawner.h"
#include "Collision.h"
#include "Camera.h"

Player player;
EnemySpawner enemySpawner;
Camera camera;

Game::Game()
	: 
	killCountFont("Fonts/pixel.ttf"),
	killCountText(killCountFont),
	killCount(0),
	deathTextFont("Fonts/pixel.ttf"),
	deathText(deathTextFont)
{
	this->killCountText.setString("Kills: 0");
	this->killCountText.setCharacterSize(24);
	this->killCountText.setFillColor(sf::Color::White);
	this->deathText.setString("You Died!");
	this->deathText.setCharacterSize(36);
	this->deathText.setFillColor(sf::Color::Red);
}

Game::~Game()
{

}

void Game::update(sf::RenderWindow& window, float dt)
{
	const sf::Vector2f deathTextSize(deathText.getLocalBounds().size);
	deathText.setOrigin(deathTextSize / 2.f);
	deathText.setPosition({ window.getSize().x / 2.f, window.getSize().y / 2.f });

	camera.update(player.position, window);
	player.update(dt, window);
	camera.update(player.position, window);
	enemySpawner.update(dt, player.position, window.getSize(), !player.isDead());

	auto& bullets = player.getBullets();
	auto& enemies = enemySpawner.getEnemies();
	for (auto bullet = bullets.begin(); bullet != bullets.end();)
	{
		auto enemy = enemies.begin();
		while (enemy != enemies.end() &&
			!Collision::checkCollision(bullet->getBounds(), (*enemy)->getBounds()))
		{
			++enemy;
		}

		if (enemy != enemies.end())
		{
			++killCount;
			enemies.erase(enemy);
			bullet = bullets.erase(bullet);
		}
		else
		{
			++bullet;
		}
	}

	for (auto enemy = enemies.begin(); enemy != enemies.end();)
	{
		if (Collision::checkCollision(player.getBounds(), (*enemy)->getBounds()))
		{
			player.takeDamage(1);
			enemy = enemies.erase(enemy);
		}
		else
		{
			++enemy;
		}
	}

	killCountText.setString("Kills: " + std::to_string(killCount));
	killCountText.setOrigin({ killCountText.getLocalBounds().size.x, 0.f });
	killCountText.setPosition({ static_cast<float>(window.getSize().x) - 20.f, 20.f });
}

void Game::render(sf::RenderTarget& target)
{
	enemySpawner.draw(target);
	player.render(target);

	target.setView(target.getDefaultView());
	player.renderUI(target);
	target.draw(killCountText);

	if (player.isDead())
		target.draw(deathText);
}