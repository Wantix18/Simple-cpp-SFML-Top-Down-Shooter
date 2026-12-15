#pragma once
#include "Game.h"

class Camera
{
private:
	sf::View cameraView;
public:
	Camera();
	~Camera();

	void update(sf::Vector2f targetPosition, sf::RenderWindow& window);
};