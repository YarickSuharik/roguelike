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
#include <ranges>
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
#include "loot_drop.hpp"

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

    void demoAlgorithms() {
        std::cout << "\n=== algorithms ===\n";

        std::vector<std::unique_ptr<rl::Skeleton>> skeletons;
        skeletons.push_back(std::make_unique<rl::Skeleton>("Alpha", rl::Position(0, 0), std::weak_ptr<rl::World>(), "S", "bone"));
        skeletons.push_back(std::make_unique<rl::Skeleton>("Beta", rl::Position(1, 0), std::weak_ptr<rl::World>(), "S", "gold"));
        skeletons.push_back(std::make_unique<rl::Skeleton>("Gamma", rl::Position(2, 0), std::weak_ptr<rl::World>(), "S", "bone gold"));
        skeletons.push_back(std::make_unique<rl::Skeleton>("Delta", rl::Position(3, 0), std::weak_ptr<rl::World>(), "S", "gem"));

        auto minIt = std::min_element(skeletons.begin(), skeletons.end(),
            [](const auto& a, const auto& b) { return a->getInventoryNumber() < b->getInventoryNumber(); });
        auto maxIt = std::max_element(skeletons.begin(), skeletons.end(),
            [](const auto& a, const auto& b) { return a->getLoot().size() < b->getLoot().size(); });
        std::cout << "min inventory: " << (*minIt)->getActorName() << " #" << (*minIt)->getInventoryNumber() << "\n";
        std::cout << "max loot length: " << (*maxIt)->getActorName() << " (" << (*maxIt)->getLoot().size() << ")\n";

        std::vector<std::string> names = { "Alpha", "Beta", "Gamma", "Delta" };
        auto nameIt = std::find(names.begin(), names.end(), "Gamma");
        std::cout << "find name Gamma: " << (nameIt != names.end() ? *nameIt : "not found") << "\n";

        auto goldIt = std::find_if(skeletons.begin(), skeletons.end(),
            [](const auto& skeleton) { return skeleton->hasLoot("gold"); });
        std::cout << "find_if loot gold: " << (*goldIt)->getActorName() << "\n";

        std::vector<std::string> lootItems = { "bone", "gold", "gem" };
        std::vector<std::string> copiedLoot(lootItems.size());
        std::copy(lootItems.begin(), lootItems.end(), copiedLoot.begin());
        std::vector<std::string> goldItems;
        std::copy_if(lootItems.begin(), lootItems.end(), std::back_inserter(goldItems),
            [](const std::string& item) { return item == "gold"; });
        std::cout << "copied loot: ";
        std::copy(copiedLoot.begin(), copiedLoot.end(), std::ostream_iterator<std::string>(std::cout, ", "));
        std::cout << "\n";
        std::cout << "copy_if gold: ";
        std::copy(goldItems.begin(), goldItems.end(), std::ostream_iterator<std::string>(std::cout, ", "));
        std::cout << "\n";

        std::vector<std::string> removable = { "bone", "gold", "gem", "gold" };
        removable.erase(std::remove(removable.begin(), removable.end(), "gold"), removable.end());
        std::erase_if(removable, [](const std::string& item) { return item == "bone"; });
        std::cout << "after remove/erase_if: ";
        std::copy(removable.begin(), removable.end(), std::ostream_iterator<std::string>(std::cout, ", "));
        std::cout << "\n";

        std::sort(skeletons.begin(), skeletons.end(),
            [](const auto& a, const auto& b) { return a->getLoot() < b->getLoot(); });
        std::vector<std::string> sortedNames;
        std::transform(skeletons.begin(), skeletons.end(), std::back_inserter(sortedNames),
            [](const auto& skeleton) { return skeleton->getActorName() + ":" + skeleton->getLoot(); });
        std::cout << "sorted by loot: ";
        std::copy(sortedNames.begin(), sortedNames.end(), std::ostream_iterator<std::string>(std::cout, ", "));
        std::cout << "\n";

        auto goldenView = skeletons | std::views::filter([](const auto& skeleton) { return skeleton->hasLoot("gold"); })
                                   | std::views::transform([](const auto& skeleton) { return skeleton->getActorName(); });
        std::vector<std::string> goldenNames;
        std::ranges::copy(goldenView, std::back_inserter(goldenNames));
        std::cout << "views filter/transform: ";
        std::copy(goldenNames.begin(), goldenNames.end(), std::ostream_iterator<std::string>(std::cout, ", "));
        std::cout << "\n";

        std::vector<std::size_t> lootLengths;
        std::transform(skeletons.begin(), skeletons.end(), std::back_inserter(lootLengths),
            [](const auto& skeleton) { return skeleton->getLoot().size(); });
        std::cout << "loot lengths: ";
        std::copy(lootLengths.begin(), lootLengths.end(), std::ostream_iterator<std::size_t>(std::cout, ", "));
        std::cout << "\n";

        bool anyGem = std::any_of(skeletons.begin(), skeletons.end(),
            [](const auto& skeleton) { return skeleton->hasLoot("gem"); });
        std::cout << "any_of gem: " << std::boolalpha << anyGem << "\n";
    }

    void demoVariant() {
        std::cout << "\n=== variant ===\n";

        std::vector<rl::LootDrop> drops = { std::string("bone"), 25, std::string("gem"), 10 };
        std::vector<std::string> descriptions;
        std::transform(drops.begin(), drops.end(), std::back_inserter(descriptions),
            [](const rl::LootDrop& drop) { return rl::describeLootDrop(drop); });

        std::copy(descriptions.begin(), descriptions.end(),
                  std::ostream_iterator<std::string>(std::cout, "\n"));
    }

    void demoCaptures(const std::shared_ptr<rl::World>& world) {
        std::cout << "\n=== captures ===\n";

        int counter = 1;
        auto byValue = [counter]() { return counter; };
        auto byReference = [&counter]() { return counter; };
        counter = 42;
        std::cout << "capture by value: " << byValue() << ", by reference: " << byReference() << "\n";

        auto heroSpawned = world->spawnActor<rl::PlayerCharacter>("CaptureHero", rl::Position(5, 4), "@");
        auto skeletonSpawned = world->spawnActor<rl::Skeleton>("CaptureSkeleton", rl::Position(18, 4), "S");
        auto hero = heroSpawned.lock();
        auto skeleton = skeletonSpawned.lock();

        std::vector<std::string> descriptions = world->describeActors();
        std::cout << "actors described with [this]:\n";
        std::copy(descriptions.begin(), descriptions.end(),
                  std::ostream_iterator<std::string>(std::cout, "\n"));

        world->destroyActor(hero.get());
        world->destroyActor(skeleton.get());
    }

    void demoFunctionField() {
        std::cout << "\n=== std::function field ===\n";

        rl::Skeleton skeleton("FuncSkeleton", rl::Position(0, 0), std::weak_ptr<rl::World>(), "S", "gold");
        skeleton.setBehavior([](const rl::Skeleton& s) {
            return s.getActorName() + " guards " + s.getLoot();
        });
        std::cout << "behavior: " << skeleton.act() << "\n";

        skeleton.setBehavior([](const rl::Skeleton& s) {
            return s.getActorName() + " flees with " + s.getLoot();
        });
        std::cout << "behavior: " << skeleton.act() << "\n";
    }

    void demoGenericLambda() {
        std::cout << "\n=== generic lambda ===\n";

        auto printValue = [](const auto& value) {
            std::cout << "value: " << value << "\n";
        };

        printValue(7);
        printValue(std::string("loot"));

        rl::Skeleton skeleton("GenericSkeleton", rl::Position(0, 0), std::weak_ptr<rl::World>(), "S", "gold");
        printValue(skeleton);

        auto containerSize = [](const auto& container) { return container.size(); };
        std::array<int, 2> tinyArray = { 1, 2 };
        std::vector<int> larger = { 1, 2, 3 };
        std::cout << "array size: " << containerSize(tinyArray) << ", vector size: " << containerSize(larger) << "\n";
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

    system("cls");
    demoAlgorithms();
    pauseBetweenDemos("see variant");

    system("cls");
    demoVariant();
    pauseBetweenDemos("see captures");

    system("cls");
    demoCaptures(gameWorld);
    pauseBetweenDemos("see function field");

    system("cls");
    demoFunctionField();
    pauseBetweenDemos("see generic lambda");

    system("cls");
    demoGenericLambda();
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