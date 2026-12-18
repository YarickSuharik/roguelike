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
        int m_maxHp = 10;
        float m_hp = 10.0f;
        int m_hpRegen = 1;
        int m_damage = 2;
        int m_armor = 0;
        int m_maxActionPoints = 1;
        int m_actionPoints = 1;
        int m_escapeChance = 20;
        int m_steps = 1;

    public:
        Character(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol);
        virtual ~Character() noexcept;

        void setController(std::unique_ptr<BaseController> controller);
        BaseController* getController() const;

        Inventory& getInventory();
        const Inventory& getInventory() const;

        int getMaxHp() const;
        float getHp() const;
        int getHpRegen() const;
        int getDamage() const;
        int getArmor() const;
        int getMaxActionPoints() const;
        int getActionPoints() const;
        int getEscapeChance() const;
        int getSteps() const;

        void setMaxHp(int maxHp);
        void setHp(float hp);
        void setHpRegen(int hpRegen);
        void setDamage(int damage);
        void setArmor(int armor);
        void setActionPoints(int actionPoints);
        void restoreActionPoints();
        void setEscapeChance(int chance);
        void setSteps(int steps);

        float dealDamage(Character& target);
        void dealHeal();
        void restoreHp();

        void addItemBonuses(const Equipment& equipment);
        void removeItemBonuses(const Equipment& equipment);

        bool equipItem(std::size_t index);
        bool unequipWeapon();
        bool unequipArmor();
        bool unequipArtifact(std::size_t index);
        bool canEquipItem(std::size_t index) const;

        virtual bool isDead() const;

        bool moveRelative(int dx, int dy);
    };

}
