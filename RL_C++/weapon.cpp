#include "weapon.hpp"
#include <utility>

namespace rl {

    Weapon::Weapon(std::string name)
        : Equipment(std::move(name)) {}

    std::string Weapon::getTypeName() const {
        return "Weapon";
    }

}
