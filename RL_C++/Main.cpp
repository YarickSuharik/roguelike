#include <Windows.h>
#include <iostream>
#include <memory>
#include "menu.hpp"
#include "world.hpp"

int main() {
    SetConsoleOutputCP(65001);

    rl::Menu menu;

    while (true) {
        rl::MainMenuResult result = menu.showMainMenu();
        if (result == rl::MainMenuResult::Exit) {
            break;
        }

        std::optional<std::string> mapFileName = menu.showMapSelection();
        if (!mapFileName) {
            continue;
        }

        auto gameWorld = std::make_shared<rl::World>();
        if (!gameWorld->initializeMap(*mapFileName)) {
            std::cout << "Failed to load map data.\n";
            std::cin.get();
            continue;
        }

        gameWorld->runGame();
    }

    return 0;
}
