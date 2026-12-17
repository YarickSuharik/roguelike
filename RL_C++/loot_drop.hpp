#pragma once
#include <string>
#include <variant>

namespace rl {

    using LootDrop = std::variant<std::string, int>;

    std::string describeLootDrop(const LootDrop& drop);

}