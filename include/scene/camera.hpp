#pragma once

#include <glm/glm.hpp>
#include <glm/ext.hpp>

class Camera {
public:
    // constructor
    Camera();

    glm::mat4 getViewMatrix() const;

    glm::mat4 getProjectionMatrix(float aspect) const;

    void processMouse(float dx, float dy);

    void moveForward(float amount);

    void moveRight(float amount);

    float fov = 45.0f;

private:
    void updateVectors(); // ÊÍÏíË ÇáÇÊÌÇåÇÊ ÈÚÏ ÊÛííÑ yaw / pitch

    // ãæŞÚ ÇáßÇãíÑÇ
    glm::vec3 position;

    // ÇÊÌÇåÇÊ
    glm::vec3 front;
    glm::vec3 right;
    glm::vec3 up;
    glm::vec3 worldUp;

    // ÒæÇíÇ ÇáÏæÑÇä
    float yaw;
    float pitch;
};