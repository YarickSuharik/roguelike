#include <Windows.h>
#include <iostream>
#include <memory>
#include "world.hpp"
#include "actor.hpp"
#include "character.hpp"
#include "player_character.hpp"
#include "base_controller.hpp"
#include "camera.hpp"
#include "position.hpp"

int main() {
    SetConsoleOutputCP(65001);

    auto gameWorld = std::make_shared<rl::World>();

    if (!gameWorld->initializeMap("[E]-Ruins.txt")) {
        std::cout << "Failed to load map data.\n";
        std::cin.get();
        return 1;
    }

    std::weak_ptr<rl::PlayerCharacter> player = gameWorld->getPlayerCharacter();
    if (player.expired()) {
        std::cout << "Player spawn point not found in map.\n";
        std::cin.get();
        return 1;
    }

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

        for (const auto& actor : gameWorld->getActors()) {
            if (actor.get() == hero.get()) {
                continue;
            }

            if (auto character = dynamic_cast<rl::Character*>(actor.get())) {
                if (auto controller = character->getController()) {
                    controller->update();
                }
            }
        }
    }

    return 0;
}
