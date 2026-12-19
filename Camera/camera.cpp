#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

Camera::Camera(glm::vec3 position, glm::vec3 up, float yaw, float pitch) : position(position), worldUp(up), yaw(yaw), pitch(pitch)
{
    updateVectors();
}

void Camera::updateVectors() 
{
    glm::vec3 f;
    f.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    f.y = sin(glm::radians(pitch));
    f.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(f);
    right = glm::normalize(glm::cross(front, worldUp));
    up    = glm::normalize(glm::cross(right, front));
}

glm::mat4 Camera::getViewMatrix() const 
{
    return glm::lookAt(position, position + front, up);
}

glm::mat4 Camera::getProjectionMatrix() const 
{
    return glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
}

void Camera::setAspect(float a) 
{ 
    aspect = a;
}

void Camera::processKeyboard(GLFWwindow* wnd, float dt) 
{
    float speed = movementSpeed * dt;
    if (glfwGetKey(wnd, GLFW_KEY_W) == GLFW_PRESS) position += speed * front;
    if (glfwGetKey(wnd, GLFW_KEY_S) == GLFW_PRESS) position -= speed * front;
    if (glfwGetKey(wnd, GLFW_KEY_D) == GLFW_PRESS) position += speed * right;
    if (glfwGetKey(wnd, GLFW_KEY_A) == GLFW_PRESS) position -= speed * right;
    if (glfwGetKey(wnd, GLFW_KEY_SPACE) == GLFW_PRESS) position += speed * up;
    if (glfwGetKey(wnd, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) position -= speed * up;
    if (glfwGetKey(wnd, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) position += speed * front * 0.5f; // ускорение
}

void Camera::processMouse(double xpos, double ypos) 
{
    if (firstMouse) { lastX = xpos; lastY = ypos; firstMouse = false; return; }
    float xoff = (xpos - lastX) * mouseSensitivity;
    float yoff = (lastY - ypos) * mouseSensitivity;
    lastX = xpos; lastY = ypos;
    yaw += xoff;
    pitch += yoff;
    if (pitch >  89.0f) pitch =  89.0f;
    if (pitch < -89.0f) pitch = -89.0f;
    updateVectors();
}