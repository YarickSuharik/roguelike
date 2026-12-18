#include "trinket.hpp"
#include <utility>

namespace rl {

    Trinket::Trinket(std::string name)
        : Item(std::move(name)) {}

    std::string Trinket::getTypeName() const {
        return "Trinket";
    }

}
