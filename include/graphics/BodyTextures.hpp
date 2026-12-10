#pragma once

#include <array>

class BodyTextures
{
public:
    enum class Id { None, Star, Mars, Jupiter };

    BodyTextures() = default;
    ~BodyTextures();

    BodyTextures(const BodyTextures&) = delete;
    BodyTextures& operator=(const BodyTextures&) = delete;

    void init();
    bool bind(Id id) const;
    void destroy();

private:
    std::array<unsigned int, 4> textures{};
};
