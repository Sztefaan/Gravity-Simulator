#include "Preset.hpp"

#include <cmath>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

std::vector<PresetBody> loadPreset(const std::filesystem::path& path)
{
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("Nie mozna otworzyc pliku " + path.string());

    std::vector<PresetBody> bodies;
    std::string line;
    for (std::size_t n = 1; std::getline(file, line); ++n)
    {
        const auto comment = line.find('#');
        if (comment != std::string::npos)
            line.erase(comment);
        std::istringstream row(line);
        if ((row >> std::ws).eof())
            continue;

        const auto error = [&](const std::string& message) {
            return std::runtime_error(path.filename().string() + ", wiersz " +
                                      std::to_string(n) + ": " + message);
        };
        const auto number = [&](const char* field) {
            std::string token;
            row >> token;
            std::istringstream input(token);
            double value;
            if (!(input >> value) || !input.eof() || !std::isfinite(value))
                throw error(std::string("Niepoprawna liczba w polu ") + field);
            return value;
        };
        Body body{};
        body.position = {number("x"), number("y"), number("z")};
        body.velocity = {number("vx"), number("vy"), number("vz")};
        body.mass = number("mass");
        body.radius = number("radius");
        if (body.mass <= 0 || body.radius <= 0)
            throw error("Masa i promien musza byc dodatnie");

        std::string name, extra;
        if (!(row >> name) || row >> extra)
            throw error("Po promieniu podaj jedna nazwe tekstury");
        BodyTextures::Id texture;
        if (name == "none") texture = BodyTextures::Id::None;
        else if (name == "star") texture = BodyTextures::Id::Star;
        else if (name == "mars") texture = BodyTextures::Id::Mars;
        else if (name == "jupiter") texture = BodyTextures::Id::Jupiter;
        else throw error("Nieznana tekstura: " + name);

        bodies.push_back({body, texture});
    }
    if (file.bad() || !file.eof())
        throw std::runtime_error("Blad odczytu pliku " + path.string());
    if (bodies.empty())
        throw std::runtime_error(path.filename().string() + ": brak cial");
    return bodies;
}
