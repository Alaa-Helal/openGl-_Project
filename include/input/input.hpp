#pragma once

#include <SFML/Window.hpp>
#include "Camera.hpp"

class Input {
public:
    void update(sf::Window& window, Camera& camera, float dt);

private:
    bool firstMouse = true;
    float lastX = 0.0f;
    float lastY = 0.0f;

    float mouseSensitivity = 0.1f;
    float moveSpeed = 2.5f;
};