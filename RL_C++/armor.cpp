#include "armor.hpp"
#include <utility>

namespace rl {

    Armor::Armor(std::string name)
        : Equipment(std::move(name)) {}

    std::string Armor::getTypeName() const {
        return "Armor";
    }

}
