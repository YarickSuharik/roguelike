#pragma once
#include "actor.hpp"
#include "inventory.hpp"
#include "position.hpp"
#include <memory>
#include <string>

namespace rl {

    class BaseController;

    // контроллер хранит слабую ссылку на персонажа, поэтому персонаж умеет отдать weak_ptr на себя
    class Character : public Actor, public std::enable_shared_from_this<Character> {
    private:
        std::unique_ptr<BaseController> m_controller;
        Inventory m_inventory;

    public:
        Character(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol);
        virtual ~Character() noexcept;

        void setController(std::unique_ptr<BaseController> controller);
        BaseController* getController() const;

        Inventory& getInventory();
        const Inventory& getInventory() const;

        bool moveRelative(int dx, int dy);
    };

}
