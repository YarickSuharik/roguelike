#include "inventory.hpp"
#include "character.hpp"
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

    bool Inventory::canEquipItem(std::size_t index) const {
        if (index >= m_items.size()) {
            return false;
        }

        const Equipment* equipment = dynamic_cast<const Equipment*>(m_items[index].get());
        if (!equipment) {
            return false;
        }

        if (dynamic_cast<const Weapon*>(equipment) || dynamic_cast<const Armor*>(equipment)) {
            return true;
        }

        if (dynamic_cast<const Artifact*>(equipment)) {
            for (const std::unique_ptr<Artifact>& artifact : m_artifacts) {
                if (!artifact) {
                    return true;
                }
            }
        }

        return false;
    }

    bool Inventory::equipItem(std::size_t index, Character& owner) {
        if (index >= m_items.size()) {
            return false;
        }

        std::unique_ptr<Item> item = std::move(m_items[index]);
        m_items.erase(m_items.begin() + static_cast<std::ptrdiff_t>(index));

        if (Weapon* weapon = dynamic_cast<Weapon*>(item.get())) {
            if (m_weapon) {
                owner.removeItemBonuses(*m_weapon);
                m_items.push_back(std::move(m_weapon));
            }

            item.release();
            m_weapon.reset(weapon);
            owner.addItemBonuses(*m_weapon);
            return true;
        }

        if (Armor* armor = dynamic_cast<Armor*>(item.get())) {
            if (m_armor) {
                owner.removeItemBonuses(*m_armor);
                m_items.push_back(std::move(m_armor));
            }

            item.release();
            m_armor.reset(armor);
            owner.addItemBonuses(*m_armor);
            return true;
        }

        if (Artifact* artifact = dynamic_cast<Artifact*>(item.get())) {
            for (std::unique_ptr<Artifact>& slot : m_artifacts) {
                if (!slot) {
                    item.release();
                    slot.reset(artifact);
                    owner.addItemBonuses(*slot);
                    return true;
                }
            }

            m_items.insert(m_items.begin() + static_cast<std::ptrdiff_t>(index), std::move(item));
            return false;
        }

        m_items.insert(m_items.begin() + static_cast<std::ptrdiff_t>(index), std::move(item));
        return false;
    }

    bool Inventory::unequipWeapon(Character& owner) {
        if (!m_weapon) {
            return false;
        }

        owner.removeItemBonuses(*m_weapon);
        m_items.push_back(std::move(m_weapon));
        return true;
    }

    bool Inventory::unequipArmor(Character& owner) {
        if (!m_armor) {
            return false;
        }

        owner.removeItemBonuses(*m_armor);
        m_items.push_back(std::move(m_armor));
        return true;
    }

    bool Inventory::unequipArtifact(std::size_t index, Character& owner) {
        if (index >= m_artifacts.size() || !m_artifacts[index]) {
            return false;
        }

        owner.removeItemBonuses(*m_artifacts[index]);
        m_items.push_back(std::move(m_artifacts[index]));
        return true;
    }

}
