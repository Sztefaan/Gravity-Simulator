#include "graphics/Trail.hpp"

#include <algorithm>

void Trail::addSample(const glm::vec3& position)
{
    samples.push_back(position);
    if (samples.size() > maxSamples)
        samples.pop_front();
}

std::size_t Trail::copyVertices(const glm::vec3& currentPosition, Vertices& vertices) const
{
    if (samples.empty())
        return 0;

    const auto end = std::copy(samples.begin(), samples.end(), vertices.begin());
    *end = currentPosition;
    return samples.size() + 1;
}
