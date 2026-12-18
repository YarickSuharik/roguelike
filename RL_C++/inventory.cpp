#include "inventory.hpp"
#include <utility>

namespace rl {

    Inventory& Inventory::operator+(Inventory& other) {
        if (this == &other) {
            return *this;
        }

        if (other.m_weapon) {
            m_items.push_back(std::move(other.m_weapon));
        }

        if (other.m_armor) {
            m_items.push_back(std::move(other.m_armor));
        }

        for (std::unique_ptr<Artifact>& artifact : other.m_artifacts) {
            if (artifact) {
                m_items.push_back(std::move(artifact));
            }
        }

        for (std::unique_ptr<Item>& item : other.m_items) {
            if (item) {
                m_items.push_back(std::move(item));
            }
        }

        other.clear();
        return *this;
    }

    void Inventory::addItem(std::unique_ptr<Item> item) {
        if (item) {
            m_items.push_back(std::move(item));
        }
    }

    void Inventory::clear() {
        m_weapon.reset();
        m_armor.reset();

        for (std::unique_ptr<Artifact>& artifact : m_artifacts) {
            artifact.reset();
        }

        m_items.clear();
    }

    const Weapon* Inventory::getWeapon() const {
        return m_weapon.get();
    }

    const Armor* Inventory::getArmor() const {
        return m_armor.get();
    }

    const Artifact* Inventory::getArtifact(std::size_t index) const {
        return index < m_artifacts.size() ? m_artifacts[index].get() : nullptr;
    }

    const std::vector<std::unique_ptr<Item>>& Inventory::getItems() const {
        return m_items;
    }

}
