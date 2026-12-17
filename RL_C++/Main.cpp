#include <Windows.h>
#include <conio.h>
#include <cstdlib>
#include <memory>
#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <algorithm>
#include <iterator>
#include <span>
#include "world.hpp"
#include "actor.hpp"
#include "character.hpp"
#include "player_character.hpp"
#include "base_controller.hpp"
#include "skeleton.hpp"
#include "ai_controller.hpp"
#include "player_controller.hpp"
#include "camera.hpp"
#include "position.hpp"

namespace {

    bool g_demoOnly = false;

    void pauseBetweenDemos(const std::string& next) {
        if (g_demoOnly) return;

        std::cout << "\nPress any key to " << next << ".\n";
        _getch();
    }

    void demoContainers(const std::shared_ptr<rl::World>& world) {
        std::cout << "\n=== containers ===\n";

        std::array<std::string, 3> actions = { "move", "attack", "loot" };
        std::cout << "array actions: " << actions[0] << ", " << actions[1] << ", " << actions[2] << "\n";

        std::vector<std::unique_ptr<rl::BaseController>> controllers;
        controllers.push_back(std::make_unique<rl::PlayerController>());
        controllers.push_back(std::make_unique<rl::AIController>());

        std::span<const std::unique_ptr<rl::BaseController>> controllerView(controllers);
        std::cout << "vector of BaseController: " << controllers.size()
                  << ", span size: " << controllerView.size() << "\n";
        std::cout << "first controller: " << *controllerView[0] << "\n";
        std::cout << "second controller: " << *controllerView[1] << "\n";

        world->logTurn("hero spawned");
        world->logTurn("skeleton moves");
        std::cout << "turn log: ";
        std::copy(world->getTurnLog().begin(), world->getTurnLog().end(),
                  std::ostream_iterator<std::string>(std::cout, " | "));
        std::cout << "\n";

        std::vector<std::string> priceLines;
        std::transform(world->getLootPrices().begin(), world->getLootPrices().end(),
                       std::back_inserter(priceLines),
                       [](const auto& entry) {
                           return entry.first + "=" + std::to_string(entry.second);
                       });
        std::cout << "loot prices: ";
        std::copy(priceLines.begin(), priceLines.end(),
                  std::ostream_iterator<std::string>(std::cout, ", "));
        std::cout << "\n";
        std::cout << "price of gold: " << world->getLootPrice("gold") << "\n";
    }

}

int main(int argc, char* argv[]) {
    SetConsoleOutputCP(65001);

    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--demo-only") {
            g_demoOnly = true;
        }
    }

    auto gameWorld = std::make_shared<rl::World>();

    if (!gameWorld->initializeMap("start_room.txt")) {
        std::cout << "Failed to load map data.\n";
        std::cin.get();
        return 1;
    }

    system("cls");
    demoContainers(gameWorld);
    pauseBetweenDemos("see algorithms");

    if (g_demoOnly) {
        return 0;
    }

    std::cout << "\nPress any key to start the game.\n";
    _getch();

    std::weak_ptr<rl::PlayerCharacter> player =
        gameWorld->spawnActor<rl::PlayerCharacter>("Hero", rl::Position(5, 4), "@");
    gameWorld->setPlayerCharacter(player);

    gameWorld->spawnActor<rl::Actor>("Chest", rl::Position(15, 2), "C");

    std::weak_ptr<rl::Skeleton> skeleton =
        gameWorld->spawnActor<rl::Skeleton>("Skeleton", rl::Position(18, 4), "S");

    auto gameCamera = std::make_shared<rl::Camera>(rl::Position(0, 0), 41, 31, gameWorld);
    gameCamera->setTrackedActor(player);
    gameWorld->registerCamera(gameCamera);
    gameCamera->refresh();

    while (true) {
        auto hero = player.lock();

        if (!hero) {
            break;
        }

        if (auto controller = hero->getController()) {
            controller->update();
        }

        if (auto skeletonCharacter = skeleton.lock()) {
            if (auto controller = skeletonCharacter->getController()) {
                controller->update();
            }
        }
    }

    return 0;
}