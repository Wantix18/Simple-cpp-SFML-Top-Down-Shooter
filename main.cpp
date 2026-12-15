#include "Game.h"
int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "SpaceShooter");
    window.setFramerateLimit(60);

	Game game;
	float dt;
	sf::Clock clock;

	while (window.isOpen())
	{
		dt = clock.restart().asSeconds();

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}

		game.update(window, dt);

		window.clear();
		game.render(window);
		window.display();
	}
    return 0;
}