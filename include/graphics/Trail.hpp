#pragma once

#include <array>
#include <cstddef>
#include <deque>
#include <glm/vec3.hpp>

class Trail
{
public:
    static constexpr std::size_t maxSamples = 90;
    using Vertices = std::array<glm::vec3, maxSamples + 1>;

    void addSample(const glm::vec3& position);
    std::size_t copyVertices(const glm::vec3& currentPosition, Vertices& vertices) const;

private:
    std::deque<glm::vec3> samples;
};
