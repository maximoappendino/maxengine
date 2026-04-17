#include "SolarSceneBuilder.h"

namespace MaxEngine {

void SolarSceneBuilder::BuildSolarSystem(Scene& scene, Device& device) {
    // Sun
    auto sun = Entity::CreateEntity();
    sun.name = "Sun";
    sun.transform.Translation = {0.0f, 0.0f, 0.0f};
    sun.transform.Scale = {8.0f, 8.0f, 8.0f};
    sun.mesh = Mesh::CreateCube(device, {1.0f, 1.0f, 0.0f}); // Yellow
    scene.AddEntity(sun);

    // Earth
    auto earth = Entity::CreateEntity();
    earth.name = "Earth";
    earth.transform.Translation = {25.0f, 0.0f, 0.0f};
    earth.transform.Scale = {2.0f, 2.0f, 2.0f};
    earth.mesh = Mesh::CreateCube(device, {0.0f, 0.5f, 1.0f}); // Blue
    scene.AddEntity(earth);

    // Moon
    auto moon = Entity::CreateEntity();
    moon.name = "Moon";
    moon.transform.Translation = {29.0f, 0.0f, 0.0f};
    moon.transform.Scale = {0.6f, 0.6f, 0.6f};
    moon.mesh = Mesh::CreateCube(device, {0.7f, 0.7f, 0.7f}); // Gray
    scene.AddEntity(moon);

    // Mars
    auto mars = Entity::CreateEntity();
    mars.name = "Mars";
    mars.transform.Translation = {-38.0f, 0.0f, 0.0f};
    mars.transform.Scale = {1.5f, 1.5f, 1.5f};
    mars.mesh = Mesh::CreateCube(device, {1.0f, 0.3f, 0.0f}); // Red/Orange
    scene.AddEntity(mars);
}

} // namespace MaxEngine
