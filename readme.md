# GravitySimulator
A real-time N-body gravity simulator written in C++ with OpenGL

## Features

### Simulation presets

Run the simulator from the project root. It opens `assets/preset_simulations/three_body.txt` at startup. To add a scene, save a `.txt` file in the same directory and open the **Preset** list in the **Symulacja** panel. Selecting a file loads it from disk. Press **Left Alt** to restart from its last successfully loaded values.

Each row describes one body. Use whitespace between fields and a decimal point for fractions. Blank lines and comments starting with `#` are ignored.

```text
# x   y   z   vx   vy   vz   mass  radius  texture
  0   0   0   0    0.1  0    1.0   0.18    mars
```

Provide at least one body with finite numeric values, positive mass and positive radius. The texture names are `star`, `mars`, `jupiter` and `none`.

## Requirements

- C++20 compiler
- CMake 3.22
- OpenGL 4.0
- libjpeg development headers and library
- Libraries: [GLFW](https://www.glfw.org/), [GLM](https://github.com/g-truc/glm), - [glad2](https://github.com/Dav1dde/glad) 

## Build

## Controls

## Project structure
