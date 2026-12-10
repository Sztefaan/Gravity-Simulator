#include "graphics/TrailRenderer.hpp"
#include "graphics/RenderBody.hpp"
#include "graphics/Shader.hpp"

#include <glad/gl.h>

TrailRenderer::~TrailRenderer()
{
    destroy();
}

void TrailRenderer::init()
{
    destroy();

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, (Trail::maxSamples + 1) * sizeof(glm::vec3),
                 nullptr, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), nullptr);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void TrailRenderer::draw(const std::vector<RenderBody>& bodies, const Shader& shader) const
{
    Trail::Vertices vertices;
    shader.setInt("uUseTexture", 0);
    shader.setMat4("uModel", glm::mat4(1.0f));
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    for (const auto& body : bodies)
    {
        const auto vertexCount = body.trail.copyVertices(body.position, vertices);
        if (vertexCount == 0)
            continue;

        glBufferSubData(GL_ARRAY_BUFFER, 0, vertexCount * sizeof(glm::vec3), vertices.data());
        shader.setVec3("uColor", body.color * 0.45f);
        glDrawArrays(GL_LINE_STRIP, 0, static_cast<GLsizei>(vertexCount));
    }
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void TrailRenderer::destroy()
{
    if (vbo != 0)
    {
        glDeleteBuffers(1, &vbo);
        vbo = 0;
    }
    if (vao != 0)
    {
        glDeleteVertexArrays(1, &vao);
        vao = 0;
    }
}
