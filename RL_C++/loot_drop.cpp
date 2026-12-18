#include "loot_drop.hpp"
#include <type_traits>

namespace rl {

    std::string describeLootDrop(const LootDrop& drop) {
        return std::visit([](const auto& value) -> std::string {
            using T = std::decay_t<decltype(value)>;

            if constexpr (std::is_same_v<T, std::string>) {
                return "item: " + value;
            } else {
                return "gold: " + std::to_string(value);
            }
        }, drop);
    }

}