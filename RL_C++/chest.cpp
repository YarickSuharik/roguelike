#include "chest.hpp"
#include "character.hpp"
#include "item_factory.hpp"
#include <utility>

namespace rl {

    Chest::Chest(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol)
        : Actor(std::move(name), startPos, worldContext, std::move(symbol)) {
        fillWithRandomItems(m_inventory);
    }

    bool Chest::onCollisionEvent(Actor* other) {
        if (Character* character = dynamic_cast<Character*>(other)) {
            character->getInventory() + m_inventory;
        }

        m_destroyed = true;
        return false;
    }

    bool Chest::isDestroyed() const {
        return m_destroyed;
    }

    Inventory& Chest::getInventory() {
        return m_inventory;
    }

    const Inventory& Chest::getInventory() const {
        return m_inventory;
    }

}
