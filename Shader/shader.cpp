#include "shader.h"

static const char *stageName(GLenum type)
{
    switch(type) {
        case GL_VERTEX_SHADER:          return "Vertex";
        case GL_FRAGMENT_SHADER:        return "Fragment";
        case GL_GEOMETRY_SHADER:        return "Geometry";
        case GL_TESS_CONTROL_SHADER:    return "TessControl";
        case GL_TESS_EVALUATION_SHADER: return "TessEvaluation";
        case GL_COMPUTE_SHADER:         return "Compute";
        default:                        return "Unknown";
    }
}

static GLuint compileStage(GLenum type, const std::string &source)
{
    GLuint shader = glCreateShader(type);
    const GLchar *src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint success = 0;
    char log[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, nullptr, log);
        glDeleteShader(shader);
        throw std::runtime_error(std::string(stageName(type)) + " shader: " + log);
    }
    return shader;
}

Shader::Shader(const std::vector<ShaderStage> &stages)
{
    if (stages.empty()) {
        throw std::runtime_error("Shader: no stages provided");
    }

    std::vector<GLuint> compiled;
    compiled.reserve(stages.size());
    
    try {
        for (const auto &stage : stages) {
            std::string code = readShaderFile(stage.path.c_str());
            if (code.empty()) {
                throw std::runtime_error(std::string("Shader file is empty/missing: " + stage.path));
            }
            compiled.push_back(compileStage(stage.type, code));
        }
    } catch (...) {
        for (GLuint s : compiled) glDeleteShader(s);
        throw;
    }

    shaderProgram = glCreateProgram();
    for (GLuint s : compiled) glAttachShader(shaderProgram, s);
    glLinkProgram(shaderProgram);

    GLint success = 0;
    char log[512];
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, nullptr, log);
        for (GLuint s : compiled) glDeleteProgram(s);
        glDeleteProgram(shaderProgram);
        shaderProgram = 0;
        throw std::runtime_error(std::string("Link: ") + log);
    }
    for (GLuint s : compiled) glDeleteProgram(s);
}

Shader::~Shader()
{
    cleanup();
}

Shader::Shader(Shader&& other) noexcept : shaderProgram(other.shaderProgram)
{
    other.shaderProgram = 0;
}

Shader& Shader::operator=(Shader&& other) noexcept
{
    if (this != &other) {
        cleanup();
        shaderProgram = other.shaderProgram;
        other.shaderProgram = 0;
    }
    return *this;
}

void Shader::cleanup()
{
    if (shaderProgram) {
        glDeleteProgram(shaderProgram);
        shaderProgram = 0;
    }
}

void Shader::use() const
{
    glUseProgram(shaderProgram);
}

GLint Shader::getUniformLocation(const std::string& name) const
{
    return glGetUniformLocation(shaderProgram, name.c_str());
}

void Shader::setMat4(const std::string& name, const glm::mat4& mat) const
{
    glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::setVec3(const std::string& name, const glm::vec3& vec) const
{
    glUniform3fv(getUniformLocation(name), 1, glm::value_ptr(vec));
}

void Shader::setVec4(const std::string& name, const glm::vec4& vec) const
{
    glUniform4fv(getUniformLocation(name), 1, glm::value_ptr(vec));
}

void Shader::setFloat(const std::string& name, float value) const
{
    glUniform1f(getUniformLocation(name), value);
}

void Shader::setInt(const std::string& name, int value) const
{
    glUniform1i(getUniformLocation(name), value);
}