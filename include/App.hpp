
#pragma once

#include <GLFW/glfw3.h>
#include "Preset.hpp"
#include "graphics/RenderBody.hpp"
#include "graphics/Renderer.hpp"
#include "graphics/CameraController.hpp"
#include "physics/Simulation.hpp"
#include <vector>
#include <string>

class App
{
public:
    App();

    void run();
    void onScroll(double yoffset);
    void onResize(int width, int height);
    void onMouseButton(int button, int action);
    void onCursorPos(double x, double y);
private:
    void selectPreset(const std::filesystem::path& path);
    void drawPresetSelector();
    void resetScene();
    std::vector<PresetBody> initialBodies;
    std::vector<std::filesystem::path> presetFiles;
    std::string activePresetName;
    std::string presetError;
    bool paused{false};
    bool drag{false};
    bool firstDrag{true};
    double lastX{0.}, lastY{0.};
    void openGlInit();
    void processInput(double dt);
    void update(double dt);
    void render();

    float simulationSpeed{1.f};
    float cameraMovementSpeed{1.f};
    int appWidth{1920}, appHeight{1080};
    GLFWwindow* window;
    Renderer renderer;
    CameraController cameraController;
    std::vector<RenderBody> renderBodies;
    unsigned trailSampleCounter{0};
    
    Simulation simulation;
    
};
