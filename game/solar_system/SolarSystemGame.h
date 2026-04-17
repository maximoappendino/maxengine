#pragma once

#include "../../engine/core/Application.h"
#include "../../engine/scene/Scene.h"
#include "SolarSceneBuilder.h"

namespace MaxEngine {

class SolarSystemGame {
public:
    SolarSystemGame();
    ~SolarSystemGame() = default;

    void Run();

private:
    Application m_App;
    Scene m_Scene;
};

} // namespace MaxEngine
