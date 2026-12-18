#pragma once
#include "armor.hpp"
#include "artifact.hpp"
#include "item.hpp"
#include "weapon.hpp"
#include <array>
#include <cstddef>
#include <memory>
#include <vector>

namespace rl {

    class Character;

    class Inventory {
    private:
        std::unique_ptr<Weapon> m_weapon;
        std::unique_ptr<Armor> m_armor;
        std::array<std::unique_ptr<Artifact>, 4> m_artifacts;
        std::vector<std::unique_ptr<Item>> m_items;

    public:
        Inventory() = default;

        Inventory& operator+(Inventory& other);

        void addItem(std::unique_ptr<Item> item);
        void clear();

        const Weapon* getWeapon() const;
        const Armor* getArmor() const;
        const Artifact* getArtifact(std::size_t index) const;
        const std::vector<std::unique_ptr<Item>>& getItems() const;

        bool canEquipItem(std::size_t index) const;
        bool equipItem(std::size_t index, Character& owner);
        bool unequipWeapon(Character& owner);
        bool unequipArmor(Character& owner);
        bool unequipArtifact(std::size_t index, Character& owner);
    };

}
