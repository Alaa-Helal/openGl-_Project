#include "Input.hpp"
#include "Camera.hpp"

void Input::update(sf::Window& window, Camera& camera, float dt)
{
    float velocity = moveSpeed * dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::W))
        camera.moveForward(velocity);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::S))
        camera.moveForward(-velocity);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::A))
        camera.moveRight(-velocity);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::D))
        camera.moveRight(velocity);

    // ====== Mouse ======
    sf::Vector2i pos = sf::Mouse::getPosition(window);
    float x = (float)pos.x;
    float y = (float)pos.y;

    if (firstMouse) {
        lastX = x;
        lastY = y;
        firstMouse = false;
    }

    float dx = x - lastX;
    float dy = lastY - y; // ãÚßæÓ

    lastX = x;
    lastY = y;

    camera.processMouse(dx * mouseSensitivity, dy * mouseSensitivity);
}