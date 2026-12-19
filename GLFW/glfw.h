#pragma once

#include <GLFW/glfw3.h>
#include <stdexcept>

class GLFW 
{
private:
    GLuint vao, vbo;
public:
    GLFW();
    ~GLFW();
};