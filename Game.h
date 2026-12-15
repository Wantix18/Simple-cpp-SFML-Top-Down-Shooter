#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <cmath>

class Game
{
private:
	sf::Font killCountFont;
	sf::Text killCountText;
	int killCount;

	sf::Font deathTextFont;
	sf::Text deathText;

public:
	Game();
	~Game();

	void update(sf::RenderWindow& window, float dt);
	void render(sf::RenderTarget& target);
};