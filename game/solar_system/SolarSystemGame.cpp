#include "SolarSystemGame.h"

namespace MaxEngine {

SolarSystemGame::SolarSystemGame() {
    SolarSceneBuilder::BuildSolarSystem(m_Scene, m_App.GetDevice());
}

void SolarSystemGame::Run() {
    m_App.Run(m_Scene);
}

} // namespace MaxEngine
