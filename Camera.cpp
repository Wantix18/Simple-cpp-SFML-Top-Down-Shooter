#include "Camera.h"

Camera::Camera()
{
	this->cameraView.setCenter({ 400.f, 300.f });
	this->cameraView.setSize({ 800.f, 600.f });
}

Camera::~Camera()
{

}

void Camera::update(sf::Vector2f targetPosition, sf::RenderWindow& window)
{
	cameraView.setCenter(targetPosition);
	cameraView.setSize({static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y)});
	window.setView(cameraView);
}