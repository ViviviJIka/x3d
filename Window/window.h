#pragma once

#include <stdexcept>
#include <string>
#include <vector>
#include <memory>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "../Camera/camera.h"
#include "../Mesh/mesh.h"
#include "../Shader/shader.h"

struct SceneObject {
    Mesh mesh;
    glm::mat4 model = glm::mat4(1.0f);
    glm::vec3 color = glm::vec3(0.8f, 0.5f, 0.3f);
    float rotationSpeed = 45.0f;
    glm::vec3 rotationAxis = glm::vec3(1.0f, 1.0f, 0.0f);
};

class Window {
    GLFWwindow* wnd = nullptr;

    std::unique_ptr<Shader> shader;

    std::vector<SceneObject> objects;

    float deltaTime = 0.0f;
    float lastFrame = 0.0f;

    Camera camera;

    void processInput();

public:
    Window(int width, int height, const char* title);
    ~Window();

    void updateProjection(int width, int height);
    void addObject(Mesh&& mesh,
                const glm::mat4& model = glm::mat4(1.0f),
                const glm::vec3& color = glm::vec3(0.8f, 0.5f, 0.3f));
    void loop();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
};