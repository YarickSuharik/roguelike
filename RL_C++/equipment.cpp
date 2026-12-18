#include "equipment.hpp"
#include <utility>

namespace rl {

    Equipment::Equipment(std::string name)
        : Item(std::move(name)) {}

}
