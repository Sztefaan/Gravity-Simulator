# Gravity Simulator

A 3D N-body simulator written in C++23. Watch three equal masses trace a figure eight, then switch to a belt of 999 asteroids orbiting a star. Every body pulls on every other body, and each leaves a trail you can inspect with the orbit camera.

![C++23](https://img.shields.io/badge/C%2B%2B-23-38658b?style=flat-square&logo=cplusplus&logoColor=white)
![OpenGL 4.0](https://img.shields.io/badge/OpenGL-4.0-496c83?style=flat-square&logo=opengl&logoColor=white)
![GLSL 4.00](https://img.shields.io/badge/GLSL-4.00-536782?style=flat-square)
![CMake 3.22+](https://img.shields.io/badge/CMake-3.22%2B-36735f?style=flat-square&logo=cmake&logoColor=white)

| Three-body system | Planetary system | Rotating ring | Asteroid belt |
| :---: | :---: | :---: | :---: |
| [![Three-body simulation](assets/readme/ThreeBody.png)](assets/readme/ThreeBody.png) | [![Planetary simulation](assets/readme/Planetary.png)](assets/readme/Planetary.png) | [![Ten equal masses rotating around their common center](assets/readme/Ring.png)](assets/readme/Ring.png) | [![Asteroid belt simulation](assets/readme/AsteroidBelt.png)](assets/readme/AsteroidBelt.png) |

## Build and run

You need a C and C++ toolchain with C++23 support, CMake 3.22 or newer, Git, OpenGL development files, a driver supporting OpenGL 4.0 core, and the libjpeg development package. On Linux, GLFW also needs development headers for the selected window system (X11 by default). CMake downloads GLFW, GLM and Dear ImGui on first configure. The GLAD loader is bundled in the repository.

From the project root, using Make or Ninja:

```sh
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release --parallel
./build-release/gravity_simulator
```

Launch from the project root so the simulator can find its shaders, textures and presets. Use the optimized `Release` build when trying the asteroid belt.

## Presets

The simulator opens the three-body scene at startup. Choose a file from **Preset** in the **Symulacja** panel to switch scenes.

| Scene | Bodies | What to watch |
| --- | ---: | --- |
| [Three-body system](assets/preset_simulations/three_body.txt) | 3 | Equal masses take turns passing through the middle of a figure eight. |
| [Planetary system](assets/preset_simulations/05_planets.txt) | 5 | Four planets orbit a central star in the same direction at different speeds. |
| [Rotating ring](assets/preset_simulations/10_ring.txt) | 10 | Ten equal masses rotate around a common center without a central star. |
| [Asteroid belt](assets/preset_simulations/1000_asteroid_belt.txt) | 1,000 | The inner edge of the belt sweeps around the star faster than the outer edge. |

## Controls

| Input | Action |
| --- | --- |
| Left mouse button + drag | Orbit the camera around its target |
| Scroll wheel | Zoom in or out |
| W / S · A / D | Move the camera target forward / backward or left / right |
| Space / Left Ctrl | Raise or lower the camera target |
| P / R | Pause or resume the simulation |
| Left Alt | Restart the current scene from its last loaded values |
| Esc | Quit |

The **Predkosc** and **Predkosc kamery** sliders independently adjust simulation and camera speed from 0.25× to 4×. Pause with **P** to move around a frozen set of trails.

## Create a scene

Save a `.txt` file in [assets/preset_simulations](assets/preset_simulations/), then open the **Preset** list and select it. Try this pair of equal masses orbiting their midpoint:

```text
# x  y  z    vx  vy  vz      mass  radius  texture
  0 -1  0     0   0  -0.5      1    0.15   mars
  0  1  0     0   0   0.5      1    0.15   jupiter
```

Each row gives the initial position, velocity, mass, visual radius and texture of one body. Use whitespace between fields and a decimal point for fractions. All numbers must be finite, and mass and radius must be positive. Valid textures are `star`, `mars`, `jupiter` and `none`. The loader skips blank lines and ignores everything after `#`.

Select the file again to load edits from disk. **Left Alt** replays the version already in memory.

## How it works

The CPU computes Newtonian gravity in double precision with `G = 1` in simulation units. Each pair is evaluated once per acceleration update, with a small softening term for close encounters. The 1,000-body belt has 499,500 distinct pairs per update. A leapfrog integrator advances the system in fixed steps of 1/120 of a simulation second.

OpenGL draws the textured spheres, star field and orbital trails using GLSL shaders. Each trail keeps the last 90 sampled positions, recording one every four physics steps. GLFW handles the window and input, GLM supplies the vector and matrix types, and Dear ImGui draws the controls.

## Project layout

| Path | Contents |
| --- | --- |
| [src/App.cpp](src/App.cpp) | Main loop, input, preset selection and simulation controls |
| [src/physics/](src/physics/) | Pairwise gravity, leapfrog integration and simulation state |
| [src/graphics/](src/graphics/) | Camera, sphere meshes, textures, shaders and trail rendering |
| [src/Preset.cpp](src/Preset.cpp) | Scene file parsing and validation |
| [include/](include/) | C++ headers for the application, physics and graphics |
| [assets/](assets/) | Preset files, GLSL shader sources, textures and screenshots |

## Texture credits

The textures in `assets/textures/` come from [Solar System Scope](https://www.solarsystemscope.com/textures/) and are licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).

## Possible improvements

- Generate sphere meshes at five levels of detail.
- Move some of the physics calculations to the GPU.
- Speed up gravity calculations for large scenes with the Barnes–Hut algorithm (typically `O(N log N)`) or the fast multipole method (`O(N)` for a fixed accuracy).
