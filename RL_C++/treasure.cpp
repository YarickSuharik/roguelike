#include "treasure.hpp"
#include <utility>

namespace rl {

    Treasure::Treasure(std::string name)
        : Item(std::move(name)) {}

    std::string Treasure::getTypeName() const {
        return "Treasure";
    }

}
