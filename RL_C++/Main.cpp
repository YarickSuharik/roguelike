#include <Windows.h>
#include <conio.h>
#include <cstdlib>
#include <memory>
#include <iostream>
#include <string>
#include <stdexcept>
#include "world.hpp"
#include "actor.hpp"
#include "character.hpp"
#include "player_character.hpp"
#include "base_controller.hpp"
#include "ai_controller.hpp"
#include "player_controller.hpp"
#include "skeleton.hpp"
#include "camera.hpp"
#include "position.hpp"
#include "i_configurable.hpp"
#include "i_move_behavior.hpp"
#include "behavior_config.hpp"
#include "invalid_step_count_error.hpp"
#include "loot_transfer_error.hpp"

namespace {

    bool g_demoOnly = false;

    void pauseBetweenDemos(const std::string& next) {
        if (g_demoOnly) return;

        std::cout << "\nPress any key to " << next << ".\n";
        _getch();
    }

    void demoMultipleInheritance() {
        std::cout << "\n=== multiple inheritance: BaseController + IConfigurable ===\n";

        rl::AIController controller;
        rl::BaseController& base = controller;
        rl::IConfigurable& configurable = controller;

        std::cout << "as BaseController: " << base.describe() << "\n";
        std::cout << "as IConfigurable: " << configurable.getBehaviorName() << "\n";

        rl::applyBehavior(configurable, "chase");

        std::cout << "after applyBehavior through interface: " << base.describe() << "\n";
    }

    void demoBinding() {
        std::cout << "\n=== early and late binding ===\n";

        rl::AIController controller;
        rl::BaseController& base = controller;

        std::cout << "non-virtual through base: " << base.getTypeName() << "\n";
        std::cout << "non-virtual through object: " << controller.getTypeName() << "\n";
        std::cout << "virtual through base: " << base.describe() << "\n";
        std::cout << "virtual through object: " << controller.describe() << "\n";
    }

    void demoBehaviorConfiguration(const std::shared_ptr<rl::World>& world) {
        std::cout << "\n=== behavior configuration ===\n";

        auto playerSpawned = world->spawnActor<rl::PlayerCharacter>("DemoHero", rl::Position(5, 4), "@");
        auto skeletonSpawned = world->spawnActor<rl::Skeleton>("DemoSkeleton", rl::Position(14, 4), "S");

        auto hero = playerSpawned.lock();
        auto skeleton = skeletonSpawned.lock();

        world->setPlayerCharacter(hero);

        rl::BaseController* controller = skeleton->getController();
        rl::IConfigurable* configurable = dynamic_cast<rl::IConfigurable*>(controller);

        if (configurable == nullptr) {
            std::cout << "controller is not configurable\n";
            return;
        }

        rl::Position start = skeleton->getActorLocation();

        std::cout << "start behavior: " << configurable->getBehaviorName() << "\n";

        for (int step = 0; step < 3; ++step) {
            controller->update();
        }

        std::cout << "after random steps: (" << skeleton->getActorLocation().x << ", "
                  << skeleton->getActorLocation().y << "), started at ("
                  << start.x << ", " << start.y << ")\n";

        rl::applyBehavior(*configurable, "chase");

        std::cout << "configured behavior: " << configurable->getBehaviorName() << "\n";

        for (int step = 0; step < 5; ++step) {
            controller->update();
        }

        std::cout << "after chasing steps: (" << skeleton->getActorLocation().x << ", "
                  << skeleton->getActorLocation().y << "), hero at ("
                  << hero->getActorLocation().x << ", " << hero->getActorLocation().y << ")\n";

        world->destroyActor(hero.get());
        world->destroyActor(skeleton.get());
    }

    void demoDynamicCast() {
        std::cout << "\n=== dynamic_cast to interface ===\n";

        std::unique_ptr<rl::BaseController> playerController = std::make_unique<rl::PlayerController>();
        std::unique_ptr<rl::BaseController> enemyController = std::make_unique<rl::AIController>();

        auto playerConfigurable = dynamic_cast<rl::IConfigurable*>(playerController.get());
        auto enemyConfigurable = dynamic_cast<rl::IConfigurable*>(enemyController.get());

        std::cout << "player controller supports IConfigurable: " << (playerConfigurable != nullptr ? "yes" : "no") << "\n";
        std::cout << "enemy controller supports IConfigurable: " << (enemyConfigurable != nullptr ? "yes" : "no") << "\n";

        if (enemyConfigurable != nullptr) {
            rl::applyBehavior(*enemyConfigurable, "chase");
            std::cout << "enemy behavior after cast: " << enemyConfigurable->getBehaviorName() << "\n";
        }

        if (playerConfigurable == nullptr) {
            std::cout << "player controller is not configurable: keyboard input is its only behavior\n";
        }
    }

    void demoExceptions() {
        std::cout << "\n=== exceptions ===\n";

        rl::Skeleton skeleton("Bone", rl::Position(0, 0), std::weak_ptr<rl::World>(), "S", "gold");
        rl::Skeleton empty("Empty", rl::Position(0, 0), std::weak_ptr<rl::World>(), "S");
        rl::Skeleton giver("Giver", rl::Position(0, 0), std::weak_ptr<rl::World>(), "S", "gem");

        try {
            skeleton.setAvailableSteps(-2);
        } catch (const rl::InvalidStepCountError& error) {
            std::cout << "caught InvalidStepCountError: " << error.what() << "\n";
        }

        try {
            skeleton.takeLootFrom(empty);
        } catch (const rl::LootTransferError& error) {
            std::cout << "caught LootTransferError: " << error.what() << "\n";
        } catch (const std::runtime_error& error) {
            std::cout << "caught runtime_error: " << error.what() << "\n";
        } catch (const std::exception& error) {
            std::cout << "caught exception: " << error.what() << "\n";
        }

        try {
            skeleton.takeLootFrom(skeleton);
        } catch (const rl::LootTransferError& error) {
            std::cout << "self transfer rejected: " << error.what() << "\n";
        }

        rl::AIController controller;

        try {
            rl::applyBehavior(controller, "teleport");
        } catch (const std::invalid_argument& error) {
            std::cout << "caught invalid_argument: " << error.what() << "\n";
        }

        skeleton.setAvailableSteps(2);
        skeleton.takeLootFrom(giver);

        std::cout << "successful steps after catch: " << skeleton.getAvailableSteps() << "\n";
        std::cout << "successful loot after catch: " << skeleton.getLoot() << "\n";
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
    demoMultipleInheritance();
    pauseBetweenDemos("see binding");

    system("cls");
    demoBinding();
    pauseBetweenDemos("see behavior configuration");

    system("cls");
    demoBehaviorConfiguration(gameWorld);
    pauseBetweenDemos("see dynamic_cast");

    system("cls");
    demoDynamicCast();
    pauseBetweenDemos("see exceptions");

    system("cls");
    demoExceptions();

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