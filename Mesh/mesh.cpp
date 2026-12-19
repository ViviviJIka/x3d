#include "mesh.h"

Mesh::Mesh(Mesh&& other) noexcept
    : vao(other.vao), vbo(other.vbo), ebo(other.ebo),
      vertexCount(other.vertexCount), indexCount(other.indexCount),
      indexed(other.indexed)
{
    other.vao = other.vbo = other.ebo = 0;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept 
{
    if (this != &other) {
        cleanup();
        vao = other.vao; vbo = other.vbo; ebo = other.ebo;
        vertexCount = other.vertexCount;
        indexCount = other.indexCount;
        indexed = other.indexed;
        other.vao = other.vbo = other.ebo = 0;
    }
    return *this;
}

void Mesh::cleanup() 
{
    if (ebo) glDeleteBuffers(1, &ebo);
    if (vbo) glDeleteBuffers(1, &vbo);
    if (vao) glDeleteVertexArrays(1, &vao);
    ebo = vbo = vao = 0;
}

void Mesh::init(const std::vector<GLfloat>& vertices) 
{
    vertexCount = vertices.size() / 6;
    indexed = false;

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GLfloat),
                 vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat),
                          (void*)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Mesh::initIndexed(const std::vector<GLfloat>& vertices,
                       const std::vector<GLuint>& indices)
{
    vertexCount = vertices.size() / 6;
    indexCount = indices.size();
    indexed = true;

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GLfloat),
                 vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint),
                 indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat),
                          (void*)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Mesh::draw() const 
{
    glBindVertexArray(vao);
    if (indexed) {
        glDrawElements(GL_TRIANGLES, (GLsizei)indexCount, GL_UNSIGNED_INT, 0);
    } else {
        glDrawArrays(GL_TRIANGLES, 0, (GLsizei)vertexCount);
    }
    glBindVertexArray(0);
}

Mesh::~Mesh() 
{ 
    cleanup(); 
}