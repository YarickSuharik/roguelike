#include "equipment.hpp"
#include <algorithm>
#include <utility>

namespace rl {

    Equipment::Equipment(std::string name)
        : Item(std::move(name)) {}

    int Equipment::getMaxHpBonus() const {
        return m_maxHpBonus;
    }

    int Equipment::getHpRegenBonus() const {
        return m_hpRegenBonus;
    }

    int Equipment::getDamageBonus() const {
        return m_damageBonus;
    }

    int Equipment::getArmorBonus() const {
        return m_armorBonus;
    }

    int Equipment::getActionPointsBonus() const {
        return m_actionPointsBonus;
    }

    int Equipment::getEscapeChanceBonus() const {
        return m_escapeChanceBonus;
    }

    int Equipment::getStepsBonus() const {
        return m_stepsBonus;
    }

    void Equipment::setMaxHpBonus(int value) {
        m_maxHpBonus = value;
    }

    void Equipment::setHpRegenBonus(int value) {
        m_hpRegenBonus = value;
    }

    void Equipment::setDamageBonus(int value) {
        m_damageBonus = value;
    }

    void Equipment::setArmorBonus(int value) {
        m_armorBonus = value;
    }

    void Equipment::setActionPointsBonus(int value) {
        m_actionPointsBonus = value;
    }

    void Equipment::setEscapeChanceBonus(int value) {
        m_escapeChanceBonus = value;
    }

    void Equipment::setStepsBonus(int value) {
        m_stepsBonus = value;
    }

    bool Equipment::hasAbility() const {
        return static_cast<bool>(m_ability);
    }

    int Equipment::getAbilityActionPoints() const {
        return m_abilityActionPoints;
    }

    void Equipment::setAbility(std::function<void(Character&, Character&)> ability, int actionPoints) {
        m_ability = std::move(ability);
        m_abilityActionPoints = actionPoints < 0 ? 0 : actionPoints;
    }

    void Equipment::activateAbility(Character& owner, Character& target) const {
        if (m_ability) {
            m_ability(owner, target);
        }
    }

}
