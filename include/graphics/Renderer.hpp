#pragma once

#include "BodyTextures.hpp"
#include "Mesh.hpp"
#include "Shader.hpp"
#include "Camera.hpp"
#include "RenderBody.hpp"
#include "TrailRenderer.hpp"

#include <vector>

class Renderer
{
public:
    Renderer(unsigned width, unsigned height);
    void init(unsigned width, unsigned height);
    void resize(unsigned width, unsigned height);
    void render(const std::vector<RenderBody>& bodies);
    void shutdown();
    Camera& getCamera() noexcept;

private:
    Shader shader;
    // std::array<Mesh,5> spheres; // spheres geometry
    Mesh sphere;
    BodyTextures bodyTextures;
    Mesh stars;
    Shader starShader;
    TrailRenderer trailRenderer;
    glm::vec2 framebufferSize{1.0f};
    Camera camera;
};
