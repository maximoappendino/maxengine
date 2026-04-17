cmake_minimum_required(VERSION 3.10)
project(VulkanTest)

set(CMAKE_CXX_STANDARD 17)

find_package(Vulkan REQUIRED)
find_package(glfw3 REQUIRED)

# GLM is header-only, we can just use it if found in standard paths
include_directories(/usr/include)

add_executable(VulkanTest main.cpp)

target_link_libraries(VulkanTest Vulkan::Vulkan glfw)

# Shader compilation
find_program(GLSLC_EXECUTABLE glslc)

if(GLSLC_EXECUTABLE)
    message(STATUS "glslc found: ${GLSLC_EXECUTABLE}")
    
    set(VERT_SHADER_SRC ${CMAKE_CURRENT_SOURCE_DIR}/shaders/shader.vert)
    set(FRAG_SHADER_SRC ${CMAKE_CURRENT_SOURCE_DIR}/shaders/shader.frag)
    set(VERT_SHADER_SPV ${CMAKE_CURRENT_SOURCE_DIR}/shaders/vert.spv)
    set(FRAG_SHADER_SPV ${CMAKE_CURRENT_SOURCE_DIR}/shaders/frag.spv)

    add_custom_command(
        OUTPUT ${VERT_SHADER_SPV}
        COMMAND ${GLSLC_EXECUTABLE} ${VERT_SHADER_SRC} -o ${VERT_SHADER_SPV}
        DEPENDS ${VERT_SHADER_SRC}
        COMMENT "Compiling vertex shader"
    )

    add_custom_command(
        OUTPUT ${FRAG_SHADER_SPV}
        COMMAND ${GLSLC_EXECUTABLE} ${FRAG_SHADER_SRC} -o ${FRAG_SHADER_SPV}
        DEPENDS ${FRAG_SHADER_SRC}
        COMMENT "Compiling fragment shader"
    )

    add_custom_target(Shaders DEPENDS ${VERT_SHADER_SPV} ${FRAG_SHADER_SPV})
    add_dependencies(VulkanTest Shaders)
else()
    message(FATAL_ERROR "glslc not found")
endif()
