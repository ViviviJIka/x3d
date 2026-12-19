#include "window.h"

Window::Window(int width, int height, const char *title)
{
    wnd = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!wnd) {
        throw std::runtime_error("Failed to create window");
    }
    glfwMakeContextCurrent(wnd);

    glewExperimental = GL_TRUE;
    GLenum err = glewInit();
    if (err != GLEW_OK) {
        glfwDestroyWindow(wnd);
        throw std::runtime_error(reinterpret_cast<const char*>(glewGetErrorString(err)));
    }

    glfwSetWindowUserPointer(wnd, this);
    glfwSetFramebufferSizeCallback(wnd, [](GLFWwindow* w, int width, int height) {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(w));
        glViewport(0, 0, width, height);
        self->updateProjection(width, height);
    });

    shader = std::make_unique<Shader>(std::vector<ShaderStage>{
        { GL_VERTEX_SHADER,   "Shader/shaders/v.glslv" },
        { GL_FRAGMENT_SHADER, "Shader/shaders/f.glslf" },
    });

    glEnable(GL_DEPTH_TEST);

    int fbW, fbH;
    glfwGetFramebufferSize(wnd, &fbW, &fbH);
    updateProjection(fbW, fbH);
    glViewport(0, 0, fbW, fbH);

    glfwSetInputMode(wnd, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(wnd, [](GLFWwindow* w, double x, double y) {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(w));
        self->camera.processMouse(x, y);
    });

    lastFrame = static_cast<float>(glfwGetTime());
}

void Window::updateProjection(int width, int height)
{
    if (height == 0) height = 1;
    camera.setAspect((float)width / (float)height);
}

void Window::processInput()
{
    camera.processKeyboard(wnd, deltaTime);

    if (glfwGetKey(wnd, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(wnd, true);
    }
}

void Window::addObject(Mesh&& mesh, const glm::mat4& model, const glm::vec3& color)
{
    SceneObject obj;
    obj.mesh = std::move(mesh);
    obj.model = model;
    obj.color = color;
    objects.push_back(std::move(obj));
}

void Window::loop()
{
    while (!glfwWindowShouldClose(wnd))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput();

        for (auto& obj : objects) {
            obj.model = glm::rotate(obj.model,
                                    glm::radians(obj.rotationSpeed * deltaTime),
                                    obj.rotationAxis);
        }

        glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader->use();
        shader->setMat4("uView",       camera.getViewMatrix());
        shader->setMat4("uProjection", camera.getProjectionMatrix());

        shader->setVec3("uLightDir",    glm::vec3(-0.5f, -1.0f, -0.5f));
        shader->setVec3("uLightColor",  glm::vec3(1.0f, 1.0f, 1.0f));
        shader->setVec3("uViewPos",     camera.getPosition());

        for (auto& obj : objects) {
            shader->setMat4("uModel", obj.model);
            shader->setVec3("uObjectColor", obj.color);
            obj.mesh.draw();
        }

        glfwSwapBuffers(wnd);
        glfwPollEvents();
    }
}

Window::~Window()
{
    objects.clear();
    if (wnd) glfwDestroyWindow(wnd);
}