#include "glfw.h"

GLFW::GLFW()
{
    if (!glfwInit()) {
        throw std::runtime_error("Error: Failed to init GLFW");
    }
}

GLFW::~GLFW()
{
    glfwTerminate();
}