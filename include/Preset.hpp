#pragma once

#include "graphics/BodyTextures.hpp"
#include "physics/Body.hpp"
#include <filesystem>
#include <vector>

struct PresetBody
{
    Body body;
    BodyTextures::Id texture;
};

std::vector<PresetBody> loadPreset(const std::filesystem::path& path);
