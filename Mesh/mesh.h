#pragma once
#include <GL/glew.h>
#include <vector>

class Mesh {
public:
    Mesh() = default;
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void init(const std::vector<GLfloat>& vertices);

    void initIndexed(const std::vector<GLfloat>& vertices,
                     const std::vector<GLuint>& indices);

    void draw() const;

    size_t getVertexCount() const { return vertexCount; }
    GLuint getVAO() const { return vao; }

private:
    GLuint vao = 0, vbo = 0, ebo = 0;
    size_t vertexCount = 0;
    size_t indexCount = 0;
    bool indexed = false;

    void cleanup();
};