#include <Windows.h>
#include <iostream>
#include <memory>
#include "world.hpp"

int main() {
    SetConsoleOutputCP(65001);

    auto gameWorld = std::make_shared<rl::World>();

    if (!gameWorld->initializeMap("[E]-Ruins.txt")) {
        std::cout << "Failed to load map data.\n";
        std::cin.get();
        return 1;
    }

    gameWorld->runGame();

    return 0;
}
