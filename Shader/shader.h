#pragma once

#include <string>
#include <vector>
#include <stdexcept>

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "read_shader.h"

struct ShaderStage {
    GLenum type;
    std::string path;
};

class Shader
{
public:
    explicit Shader(const std::vector <ShaderStage> &stages);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    void use() const;

    void setMat4(const std::string &name, const glm::mat4 &mat) const;
    void setVec3(const std::string &name, const glm::vec3 &vec) const;
    void setVec4(const std::string &name, const glm::vec4 &vec) const;
    void setFloat(const std::string &name, float value) const;
    void setInt(const std::string &name, int value) const;
    
private:
    GLuint shaderProgram = 0;

    GLint getUniformLocation(const std::string &name) const;
    void cleanup();
};