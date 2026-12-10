#pragma once

#include "BodyTextures.hpp"
#include "Trail.hpp"

#include <glm/vec3.hpp>

struct RenderBody
{
    using Texture = BodyTextures::Id;

    glm::vec3 position{0.0f};
    float radius = 1.0f;
    glm::vec3 color{1.0f};
    unsigned detail = 0;
    Trail trail;
    Texture texture = Texture::None;
};
