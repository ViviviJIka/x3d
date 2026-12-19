#pragma once

#include <glm/glm.hpp>
#include <GLFW/glfw3.h>

class Camera {
public:
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f),
           glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f),
           float yaw = -90.0f, float pitch = 0.0f);

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix() const;

    void setAspect(float aspect);
    void processKeyboard(GLFWwindow* wnd, float deltaTime);
    void processMouse(double xpos, double ypos);

    glm::vec3 getPosition() const { return position; }

private:
    glm::vec3 position;
    glm::vec3 front;
    glm::vec3 up;
    glm::vec3 right;
    glm::vec3 worldUp;

    float yaw, pitch;
    float movementSpeed = 2.5f;
    float mouseSensitivity = 0.05f;
    float fov = 45.0f;
    float nearPlane = 0.1f, farPlane = 100.0f;
    float aspect = 1.0f;

    float lastX = 400.0f, lastY = 300.0f;
    bool firstMouse = true;

    void updateVectors();
};