cmake_minimum_required(VERSION 3.22)

project(gravity_simulator LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# GLFW
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.3.10
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glfw)

# GLM
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glm)

# OpenGL
find_package(OpenGL REQUIRED)
find_package(JPEG REQUIRED)
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.92.5
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui)

add_library(imgui STATIC
    "${imgui_SOURCE_DIR}/imgui.cpp"
    "${imgui_SOURCE_DIR}/imgui_draw.cpp"
    "${imgui_SOURCE_DIR}/imgui_tables.cpp"
    "${imgui_SOURCE_DIR}/imgui_widgets.cpp"
    "${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp"
    "${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp"
)

target_include_directories(imgui PUBLIC
    "${imgui_SOURCE_DIR}"
    "${imgui_SOURCE_DIR}/backends"
)

target_compile_definitions(imgui PRIVATE GLFW_INCLUDE_NONE)
target_link_libraries(imgui PRIVATE glfw OpenGL::GL ${CMAKE_DL_LIBS})
# GLAD 2
add_library(glad STATIC
    external/glad/src/gl.c
)

target_include_directories(glad PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include"
)

# Application
add_executable(${PROJECT_NAME}
    main.cpp
    src/App.cpp
    src/Preset.cpp

    src/graphics/Camera.cpp
    src/graphics/CameraController.cpp
    src/graphics/BodyTextures.cpp
    src/graphics/Renderer.cpp
    src/graphics/Trail.cpp
    src/graphics/TrailRenderer.cpp
    src/graphics/Shader.cpp
    src/graphics/Mesh.cpp
    src/graphics/MeshGenerator.cpp

    src/physics/Gravity.cpp
    src/physics/Simulation.cpp
    src/physics/Integrator.cpp
    
    include/App.hpp
    include/Preset.hpp
    
    include/graphics/Camera.hpp
    include/graphics/CameraController.hpp
    include/graphics/BodyTextures.hpp
    include/graphics/RenderBody.hpp
    include/graphics/Renderer.hpp
    include/graphics/Trail.hpp
    include/graphics/TrailRenderer.hpp
    include/graphics/Shader.hpp
    include/graphics/MeshGenerator.hpp

    include/physics/Body.hpp 
    include/physics/Gravity.hpp
    include/physics/Simulation.hpp
    include/physics/Integrator.hpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# Required compile definitions
target_compile_definitions(${PROJECT_NAME} PRIVATE
    GLFW_INCLUDE_NONE
    GLM_ENABLE_EXPERIMENTAL
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    OpenGL::GL
    JPEG::JPEG
    glad
    glm::glm
    imgui
)
