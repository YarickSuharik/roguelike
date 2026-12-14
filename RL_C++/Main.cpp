#include <Windows.h>
#include <conio.h>
#include <cstdlib>
#include <memory>
#include <iostream>
#include <string>
#include <vector>
#include "world.hpp"
#include "actor.hpp"
#include "character.hpp"
#include "player_character.hpp"
#include "base_controller.hpp"
#include "skeleton.hpp"
#include "ai_controller.hpp"
#include "player_controller.hpp"
#include "i_configurable.hpp"
#include "controller_list.hpp"
#include "camera.hpp"
#include "position.hpp"
#include "numeric_utils.hpp"

namespace {

    bool g_demoOnly = false;

    void pauseBetweenDemos(const std::string& next) {
        if (g_demoOnly) return;

        std::cout << "\nPress any key to " << next << ".\n";
        _getch();
    }

    void demoFindActor(const std::shared_ptr<rl::World>& world) {
        std::cout << "\n=== overloaded findActor ===\n";

        auto spawned = world->spawnActor<rl::Skeleton>("SearchSkeleton", rl::Position(18, 4), "S");
        auto skeleton = spawned.lock();

        auto byName = world->findActor("SearchSkeleton");
        auto byPosition = world->findActor(rl::Position(18, 4));

        if (byName) {
            std::cout << "found by name: " << byName->getActorName()
                      << " at (" << byName->getActorLocation().x << ", " << byName->getActorLocation().y << ")\n";
        }

        if (byPosition) {
            std::cout << "found by position: " << byPosition->getActorName()
                      << " at (" << byPosition->getActorLocation().x << ", " << byPosition->getActorLocation().y << ")\n";
        }

        world->destroyActor(skeleton.get());
    }

    void demoOperators() {
        std::cout << "\n=== operator overloading ===\n";

        rl::Position a(2, 3);
        rl::Position b(4, 5);
        rl::Position sum = a + b;

        std::cout << "a + b = (" << sum.x << ", " << sum.y << ")\n";

        a += b;
        std::cout << "a += b -> (" << a.x << ", " << a.y << ")\n";
        std::cout << std::boolalpha;
        std::cout << "a == b: " << (a == b) << "\n";

        rl::Skeleton first("First", rl::Position(0, 0), std::weak_ptr<rl::World>(), "S", "bone");
        rl::Skeleton second("Second", rl::Position(0, 0), std::weak_ptr<rl::World>(), "S", "gold");

        std::cout << "first == second: " << (first == second) << "\n";
        std::cout << "first < second: " << (first < second) << "\n";
        std::cout << "second > first: " << (second > first) << "\n";

        auto order = first <=> second;
        std::cout << "first <=> second: " << (order < 0 ? "less" : (order > 0 ? "greater" : "equal")) << "\n";
    }

    void demoOutputOperators() {
        std::cout << "\n=== output operators ===\n";

        rl::Skeleton skeleton("Printed", rl::Position(0, 0), std::weak_ptr<rl::World>(), "S", "gold");
        std::cout << skeleton << "\n";

        std::unique_ptr<rl::BaseController> controller = std::make_unique<rl::AIController>();
        rl::BaseController& base = *controller;
        std::cout << base << "\n";
    }

    void demoTemplateFunction() {
        std::cout << "\n=== template function ===\n";

        std::vector<int> integers = { 1, 2, 3 };
        std::vector<double> doubles = { 1.5, 2.5, 3.0 };

        std::cout << "sum of ints: " << rl::sumValues(integers) << "\n";
        std::cout << "sum of doubles: " << rl::sumValues(doubles) << "\n";
    }

    void demoControllerList() {
        std::cout << "\n=== template class ControllerList ===\n";

        rl::ControllerList<rl::PlayerController> players;
        players.add(std::make_unique<rl::PlayerController>());
        players.add(std::make_unique<rl::PlayerController>());

        rl::ControllerList<rl::AIController> enemies;
        enemies.add(std::make_unique<rl::AIController>());
        enemies.add(std::make_unique<rl::AIController>());

        std::cout << "players: " << players.size() << "\n";
        std::cout << "enemies: " << enemies.size() << "\n";
        std::cout << "first player controller: " << *players.at(0) << "\n";
        std::cout << "first enemy controller: " << *enemies.at(0) << "\n";

        std::cout << "PlayerController in players: " << players.countOf<rl::PlayerController>() << "\n";
        std::cout << "AIController in enemies: " << enemies.countOf<rl::AIController>() << "\n";
        std::cout << "PlayerController in enemies: " << enemies.countOf<rl::PlayerController>() << "\n";
        std::cout << "IConfigurable in enemies: " << enemies.countOf<rl::IConfigurable>() << "\n";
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
    demoFindActor(gameWorld);
    pauseBetweenDemos("see operator overloading");

    system("cls");
    demoOperators();
    pauseBetweenDemos("see output operators");

    system("cls");
    demoOutputOperators();
    pauseBetweenDemos("see template function");

    system("cls");
    demoTemplateFunction();
    pauseBetweenDemos("see template class");

    system("cls");
    demoControllerList();
    pauseBetweenDemos("start the game");

    if (g_demoOnly) {
        return 0;
    }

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