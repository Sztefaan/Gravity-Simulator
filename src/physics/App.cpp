
#include "App.hpp"

#include<imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <glad/gl.h>
#include <algorithm>
#include <iterator>
#include <stdexcept>

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    if (width == 0 || height == 0) return;

    if (auto* app = static_cast<App*>(glfwGetWindowUserPointer(window)))
        app->onResize(width, height);
}
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    if (auto* app = static_cast<App*>(glfwGetWindowUserPointer(window)))
        app->onMouseButton(button, action);
}

void cursor_pos_callback(GLFWwindow* window, double x, double y)
{
    if (auto* app = static_cast<App*>(glfwGetWindowUserPointer(window)))
        app->onCursorPos(x, y);
}

void App::onMouseButton(int button, int action)
{
    if (button != GLFW_MOUSE_BUTTON_LEFT) return;

    if (action == GLFW_PRESS)
    {
        drag = true;
        firstDrag = true;
    }
    else if (action == GLFW_RELEASE)
    {
        drag = false;
    }
}

void App::onCursorPos(double x, double y)
{
    if (!drag) return;

    if (firstDrag)
    {
        lastX = x;
        lastY = y;
        firstDrag = false;
        return;
    }

    constexpr float sensitivity = 0.005f;
    float dx = static_cast<float>(x - lastX);
    float dy = static_cast<float>(y - lastY);
    lastX = x;
    lastY = y;

    cameraController.changeAngle(dx * sensitivity, dy * sensitivity);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    if (auto* app = static_cast<App*>(glfwGetWindowUserPointer(window)))
        app->onScroll(yoffset);
}

void App::onScroll(double yoffset)
{
    cameraController.changeDistance(static_cast<float>(std::pow(1.1, -yoffset)));
}

void App::onResize(int width, int height)
{
    renderer.resize(width, height);
}


void App::openGlInit(){
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DEPTH_BITS, 24);
    glfwWindowHint(GLFW_STENCIL_BITS, 8);
}

App::App() : renderer(appWidth, appHeight), cameraController(renderer.getCamera()){
    openGlInit();
    window = glfwCreateWindow(appWidth, appHeight, "Gravity simulator", NULL, NULL);
    if (window == NULL)
    {
        glfwTerminate();
        throw(std::runtime_error("Failed to create GLFW window"));
    }
    glfwMakeContextCurrent(window);
    glfwSetWindowUserPointer(window, this);   
    if(!gladLoadGL(reinterpret_cast<GLADloadfunc>(glfwGetProcAddress))){
        glfwDestroyWindow(window);
        glfwTerminate();
        throw std::runtime_error("Failed to initialize GLAD");
    }
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_pos_callback);
    glfwSetScrollCallback(window, scroll_callback);
    int framebufferWidth, framebufferHeight;
    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    renderer.init(framebufferWidth, framebufferHeight);
    
    // for (unsigned i = 0; i < 5; ++i) // temporary RenderBody generation for testing purposes 
    // {
    //     RenderBody b;
    //     b.position = glm::vec3(-5.0f + i * 2.5f, 0.0f, 0.0f);
    //     b.radius   = 1.0f;
    //     b.color    = glm::vec3((i + 1) * 0.2f);
    //     b.detail      = i;
    //     renderBodies.push_back(b);
    // }
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 400 core");
    resetScene();

}
void App::resetScene(){
    simulation.clear();

    // The paths start in the YZ plane, facing the default camera.
    const glm::dvec3 firstVelocity{0.0, 0.47, 0.46};
    const glm::dvec3 secondVelocity{0.0, 0.45, 0.49};
    simulation.addBody(Body{
        .position = {0.0, 0.24, -0.97},
        .velocity = firstVelocity,
        .mass = 1.0,
        .radius = 0.18,
    });

    simulation.addBody(Body{
        .position = {0.0, -0.24, 0.97},
        .velocity = secondVelocity,
        .mass = 1.0,
        .radius = 0.18,
    });

    simulation.addBody(Body{
        .position = {0.0, 0.0, 0.0},
        .velocity = -(firstVelocity + secondVelocity),
        .mass = 1.0,
        .radius = 0.22,
    });

    const auto& bodies = simulation.getBodies();
    renderBodies.clear();
    renderBodies.resize(bodies.size());
    renderBodies[0].texture = RenderBody::Texture::Star;
    renderBodies[1].texture = RenderBody::Texture::Mars;
    renderBodies[2].texture = RenderBody::Texture::Jupiter;
    trailSampleCounter = 0;
    for (std::size_t i = 0; i < bodies.size(); ++i)
        renderBodies[i].trail.emplace_back(bodies[i].position);
}
void App::run()
{
    constexpr double fixedDt = 1.0 / 120.0;
    constexpr double maxFrameTime = 0.25;

    double accumulator = 0.0;
    double previous = glfwGetTime();
    while (!glfwWindowShouldClose(window))
    {
        double frameTime = glfwGetTime();
        frameTime = std::min(frameTime - previous, maxFrameTime);
        previous = glfwGetTime();
        if(!paused){
            accumulator += frameTime * simulationSpeed;
        }

        processInput(frameTime);

        while (accumulator >= fixedDt)
        {
            update(fixedDt);
            accumulator -= fixedDt;
        }

        render();
        glfwPollEvents();
    }
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    renderer.shutdown();
    glfwDestroyWindow(window);
    glfwTerminate();
}

void App::processInput(double dt)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE)==GLFW_PRESS)
        glfwSetWindowShouldClose(window,true);

    glm::vec3 dir(0.f);
    if(glfwGetKey(window, GLFW_KEY_W)==GLFW_PRESS)
        dir.z += 1.0f;
    if(glfwGetKey(window, GLFW_KEY_S)==GLFW_PRESS)
        dir.z -= 1.0f;
    if(glfwGetKey(window, GLFW_KEY_D)==GLFW_PRESS)
        dir.x += 1.0f;
    if(glfwGetKey(window, GLFW_KEY_A)==GLFW_PRESS)
        dir.x -= 1.0f;
    if(glfwGetKey(window, GLFW_KEY_SPACE)==GLFW_PRESS)
        dir.y += 1.0f;
    if(glfwGetKey(window, GLFW_KEY_LEFT_CONTROL)==GLFW_PRESS)
        dir.y -= 1.0f;
    if(glfwGetKey(window, GLFW_KEY_P)==GLFW_PRESS)
        paused = true;
    if(glfwGetKey(window, GLFW_KEY_R)==GLFW_PRESS)
        paused = false;
    if(glfwGetKey(window, GLFW_KEY_LEFT_ALT)==GLFW_PRESS)
        resetScene();
    cameraController.moveTarget(dir, static_cast<float>(dt) * cameraMovementSpeed);

}

void App::update(double dt)
{
    if (paused)
        return;

    simulation.step(dt);

    constexpr unsigned stepsPerSample = 4;
    if (++trailSampleCounter < stepsPerSample)
        return;
    trailSampleCounter = 0;

    const auto& bodies = simulation.getBodies();
    for (std::size_t i = 0; i < bodies.size(); ++i)
    {
        auto& trail = renderBodies[i].trail;
        if (trail.size() == RenderBody::maxTrailSamples)
            trail.pop_front();
        trail.emplace_back(bodies[i].position);
    }
}

void App::render()
{
    constexpr glm::vec3 bodyColors[] = {
        {0.35f, 0.65f, 1.0f},
        {1.0f, 0.45f, 0.25f},
        {1.0f, 0.82f, 0.35f},
    };
    const auto& bodies = simulation.getBodies();
    for (std::size_t i = 0; i < bodies.size(); ++i)
    {
        const Body& body = bodies[i];
        RenderBody& visual = renderBodies[i];

        visual.position = glm::vec3(body.position);
        visual.radius = static_cast<float>(body.radius);
        visual.color = bodyColors[i % std::size(bodyColors)];
    }
    renderer.render(renderBodies);

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    if (ImGui::Begin("Symulacja"))
    {
        ImGui::SliderFloat("Predkosc", &simulationSpeed, 0.25f, 4.0f, "%.2fx");
        ImGui::SliderFloat("Predkosc kamery", &cameraMovementSpeed, 0.25f, 4.0f, "%.2fx");
        ImGui::Checkbox("Pauza", &paused);
    }
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
}

