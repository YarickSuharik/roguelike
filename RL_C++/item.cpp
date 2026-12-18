#include "item.hpp"
#include <utility>

namespace rl {

    Item::Item(std::string name)
        : m_name(std::move(name)) {}

    const std::string& Item::getName() const {
        return m_name;
    }

}
