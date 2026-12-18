#pragma once
#include "actor.hpp"
#include "inventory.hpp"
#include <string>

namespace rl {

    class Chest : public Actor {
    private:
        Inventory m_inventory;

    public:
        Chest(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol);

        bool onCollisionEvent(Actor* other) override;

        Inventory& getInventory();
        const Inventory& getInventory() const;
    };

}
