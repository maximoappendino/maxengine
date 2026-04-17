# MaxEngine - Hello Triangle

This is a "Hello Triangle" application built using Vulkan, GLFW, and GLM, based on the [Vulkan Tutorial](https://vulkan-tutorial.com/).

## Prerequisites

- Vulkan SDK
- GLFW3
- GLM
- CMake
- A C++17 compatible compiler (e.g., GCC 7+, Clang 5+)

## Project Structure

- `main.cpp`: The main application source code.
- `shaders/`: Contains the GLSL vertex and fragment shaders.
- `CMakeLists.txt`: CMake configuration for building the project and compiling shaders.
- `run.sh`: A simple script to run the compiled executable.

## Building the Project

To build the project, run:

```bash
mkdir -p build
cd build
cmake ..
make
```

This will also compile the shaders from `shaders/*.vert` and `shaders/*.frag` into SPIR-V format (`*.spv`).

## Running the Application

To run the application from the root directory:

```bash
./run.sh
```

Ensure you are in an environment with graphical output (e.g., a local X11 session or Wayland).

## Shaders

The shaders are located in the `shaders` directory:
- `shader.vert`: Vertex shader (hardcoded triangle positions and colors).
- `shader.frag`: Fragment shader (passes through the color).
