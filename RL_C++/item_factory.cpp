#include "item_factory.hpp"
#include "armor.hpp"
#include "artifact.hpp"
#include "inventory.hpp"
#include "treasure.hpp"
#include "weapon.hpp"
#include <array>
#include <memory>
#include <random>
#include <string>

namespace rl {

    namespace {

        std::mt19937& randomGenerator() {
            static std::mt19937 generator(std::random_device{}());
            return generator;
        }

        std::unique_ptr<Item> createRandomItem() {
            static const std::array<std::string, 3> TREASURES = { "Gold", "Gem", "Bone" };
            static const std::array<std::string, 3> WEAPONS = { "Sword", "Axe", "Dagger" };
            static const std::array<std::string, 3> ARMORS = { "Leather Armor", "Chain Mail", "Plate Armor" };
            static const std::array<std::string, 3> ARTIFACTS = { "Ring", "Amulet", "Chalice" };

            std::uniform_int_distribution<int> typeDistribution(0, 3);
            std::uniform_int_distribution<std::size_t> nameDistribution(0, 2);

            switch (typeDistribution(randomGenerator())) {
            case 0:
                return std::make_unique<Treasure>(TREASURES[nameDistribution(randomGenerator())]);
            case 1:
                return std::make_unique<Weapon>(WEAPONS[nameDistribution(randomGenerator())]);
            case 2:
                return std::make_unique<Armor>(ARMORS[nameDistribution(randomGenerator())]);
            default:
                return std::make_unique<Artifact>(ARTIFACTS[nameDistribution(randomGenerator())]);
            }
        }

        int randomItemCount() {
            std::uniform_int_distribution<int> distribution(0, 99);
            int roll = distribution(randomGenerator());

            if (roll < 75) {
                return 1;
            }
            if (roll < 95) {
                return 2;
            }
            return 3;
        }

    }

    void fillWithRandomItems(Inventory& inventory) {
        int count = randomItemCount();

        for (int i = 0; i < count; ++i) {
            inventory.addItem(createRandomItem());
        }
    }

}
