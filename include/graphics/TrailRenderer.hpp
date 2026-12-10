#pragma once

#include <vector>

struct RenderBody;
class Shader;

class TrailRenderer
{
public:
    TrailRenderer() = default;
    ~TrailRenderer();

    TrailRenderer(const TrailRenderer&) = delete;
    TrailRenderer& operator=(const TrailRenderer&) = delete;

    void init();
    void draw(const std::vector<RenderBody>& bodies, const Shader& shader) const;
    void destroy();

private:
    unsigned int vao{0};
    unsigned int vbo{0};
};
