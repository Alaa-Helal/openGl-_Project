#include "Camera.hpp"
#include <cmath>

Camera::Camera()
{
    position = glm::vec3(2.4f, 0.0f, 0.0f);
    worldUp = glm::vec3(0.0f, 0.0f, 1.0f);

    yaw = 180.0f;
    pitch = 0.0f;

    updateVectors();
}

glm::mat4 Camera::getViewMatrix() const
{
    return glm::lookAt(
        position,
        position + front,
        up
    );
}

glm::mat4 Camera::getProjectionMatrix(float aspect) const
{
    return glm::perspective(
        glm::radians(fov),
        aspect,
        0.1f,
        1000.0f
    );
}

void Camera::processMouse(float dx, float dy)
{
    yaw += dx;
    pitch += dy;

    if (pitch > 89.0f)  pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    updateVectors();
}

void Camera::moveForward(float amount)
{
    position += front * amount;
}

void Camera::moveRight(float amount)
{
    position += right * amount;
}

void Camera::updateVectors()
{
    glm::vec3 f;
    f.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    f.y = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    f.z = sin(glm::radians(pitch));

    front = glm::normalize(f);
    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}