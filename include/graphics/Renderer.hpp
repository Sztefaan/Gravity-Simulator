#pragma once

#include "Mesh.hpp"
#include "Shader.hpp"
#include "Camera.hpp"
#include <cstddef>
#include <deque>

struct RenderBody
{
    static constexpr std::size_t maxTrailSamples = 90;

    glm::vec3 position{0.0f};
    float radius = 1.0f;
    glm::vec3 color{1.0f};
    unsigned detail = 0; 
    std::deque<glm::vec3> trail;
};
// struct RenderStyle{
//     glm::vec3 color{1.0f};
//     unsigned detail = 0; 
// };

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
    Mesh stars;
    Shader starShader;
    unsigned int trailVao{0};
    unsigned int trailVbo{0};
    glm::vec2 framebufferSize{1.0f};
    Camera camera;
};
