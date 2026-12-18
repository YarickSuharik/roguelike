#include "equipment.hpp"
#include <algorithm>
#include <utility>

namespace rl {

    Equipment::Equipment(std::string name)
        : Item(std::move(name)) {}

    int Equipment::getActionPoints() const {
        return m_actionPoints;
    }

    void Equipment::setActionPoints(int actionPoints) {
        m_actionPoints = std::max(0, actionPoints);
    }

}
