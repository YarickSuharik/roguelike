#pragma once
#include "item.hpp"
#include <functional>

namespace rl {

    class Character;

    class Equipment : public Item {
    private:
        int m_maxHpBonus = 0;
        int m_hpRegenBonus = 0;
        int m_damageBonus = 0;
        int m_armorBonus = 0;
        int m_actionPointsBonus = 0;
        int m_escapeChanceBonus = 0;
        int m_stepsBonus = 0;
        std::function<void(Character&, Character&)> m_ability;
        int m_abilityActionPoints = 0;

    public:
        explicit Equipment(std::string name);

        int getMaxHpBonus() const;
        int getHpRegenBonus() const;
        int getDamageBonus() const;
        int getArmorBonus() const;
        int getActionPointsBonus() const;
        int getEscapeChanceBonus() const;
        int getStepsBonus() const;

        void setMaxHpBonus(int value);
        void setHpRegenBonus(int value);
        void setDamageBonus(int value);
        void setArmorBonus(int value);
        void setActionPointsBonus(int value);
        void setEscapeChanceBonus(int value);
        void setStepsBonus(int value);

        bool hasAbility() const;
        int getAbilityActionPoints() const;
        void setAbility(std::function<void(Character&, Character&)> ability, int actionPoints);
        void activateAbility(Character& owner, Character& target) const;
    };

}
