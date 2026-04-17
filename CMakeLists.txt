cmake_minimum_required(VERSION 3.10)
project(MaxEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Vulkan REQUIRED)
find_package(glfw3 REQUIRED)

# Include directories
include_directories(/usr/include)

# Engine Library
set(ENGINE_SOURCES
    engine/core/Application.cpp
    engine/core/Log.cpp
    engine/core/Time.cpp
    engine/platform/Window.cpp
    engine/render/Device.cpp
    engine/render/Swapchain.cpp
    engine/render/Pipeline.cpp
    engine/render/Renderer.cpp
    engine/render/Mesh.cpp
    engine/render/Camera.cpp
    engine/math/Transform.cpp
    engine/scene/Scene.cpp
)

add_library(maxengine_engine ${ENGINE_SOURCES})
target_link_libraries(maxengine_engine Vulkan::Vulkan glfw)

# Game Library
set(GAME_SOURCES
    game/solar_system/SolarSceneBuilder.cpp
    game/solar_system/SolarSystemGame.cpp
)

add_library(maxengine_game ${GAME_SOURCES})
target_link_libraries(maxengine_game maxengine_engine)

# Main Executable
add_executable(MaxEngine main.cpp)
target_link_libraries(MaxEngine maxengine_game)

# Shader compilation
find_program(GLSLC_EXECUTABLE glslc)

if(GLSLC_EXECUTABLE)
    message(STATUS "glslc found: ${GLSLC_EXECUTABLE}")
    
    set(VERT_SHADER_SRC ${CMAKE_CURRENT_SOURCE_DIR}/shaders/shader.vert)
    set(FRAG_SHADER_SRC ${CMAKE_CURRENT_SOURCE_DIR}/shaders/shader.frag)
    set(VERT_SHADER_SPV ${CMAKE_BINARY_DIR}/shaders/vert.spv)
    set(FRAG_SHADER_SPV ${CMAKE_BINARY_DIR}/shaders/frag.spv)

    add_custom_command(
        OUTPUT ${VERT_SHADER_SPV}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/shaders
        COMMAND ${GLSLC_EXECUTABLE} ${VERT_SHADER_SRC} -o ${VERT_SHADER_SPV}
        DEPENDS ${VERT_SHADER_SRC}
        COMMENT "Compiling vertex shader"
    )

    add_custom_command(
        OUTPUT ${FRAG_SHADER_SPV}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/shaders
        COMMAND ${GLSLC_EXECUTABLE} ${FRAG_SHADER_SRC} -o ${FRAG_SHADER_SPV}
        DEPENDS ${FRAG_SHADER_SRC}
        COMMENT "Compiling fragment shader"
    )

    add_custom_target(Shaders DEPENDS ${VERT_SHADER_SPV} ${FRAG_SHADER_SPV})
    add_dependencies(MaxEngine Shaders)
else()
    message(FATAL_ERROR "glslc not found")
endif()
