#pragma once

#include "../../engine/scene/Scene.h"
#include "../../engine/render/Device.h"

namespace MaxEngine {

class SolarSceneBuilder {
public:
    static void BuildSolarSystem(Scene& scene, Device& device);
};

} // namespace MaxEngine
