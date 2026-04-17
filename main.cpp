#include "game/solar_system/SolarSystemGame.h"
#include <iostream>
#include <stdexcept>

int main() {
    MaxEngine::SolarSystemGame game;

    try {
        game.Run();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
