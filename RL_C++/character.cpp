#include "character.hpp"
#include "base_controller.hpp"
#include "world.hpp"
#include <algorithm>
#include <utility>

namespace rl {

    Character::Character(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol)
        : Actor(std::move(name), startPos, worldContext, std::move(symbol)) {}

    Character::~Character() noexcept = default;

    // вызывать после того, как объект создан через spawnActor: shared_from_this() требует живого владельца
    void Character::setController(std::unique_ptr<BaseController> controller) {
        m_controller = std::move(controller);

        if (m_controller) {
            m_controller->possess(shared_from_this());
        }
    }

    BaseController* Character::getController() const {
        return m_controller.get();
    }

    Inventory& Character::getInventory() {
        return m_inventory;
    }

    const Inventory& Character::getInventory() const {
        return m_inventory;
    }

    int Character::getMaxHp() const {
        return m_maxHp;
    }

    float Character::getHp() const {
        return m_hp;
    }

    int Character::getHpRegen() const {
        return m_hpRegen;
    }

    int Character::getDamage() const {
        return m_damage;
    }

    int Character::getArmor() const {
        return m_armor;
    }

    int Character::getActionPoints() const {
        return m_actionPoints;
    }

    int Character::getEscapeChance() const {
        return m_escapeChance;
    }

    void Character::setHp(float hp) {
        m_hp = std::clamp(hp, 0.0f, static_cast<float>(m_maxHp));
    }

    void Character::setDamage(int damage) {
        m_damage = std::max(0, damage);
    }

    void Character::setArmor(int armor) {
        m_armor = std::clamp(armor, 0, 100);
    }

    void Character::setActionPoints(int actionPoints) {
        m_actionPoints = std::max(0, actionPoints);
    }

    void Character::setEscapeChance(int chance) {
        m_escapeChance = std::clamp(chance, 0, 100);
    }

    float Character::dealDamage(Character& target) {
        float damage = std::max(0.0f, static_cast<float>(m_damage) *
                                         (1.0f - static_cast<float>(target.getArmor()) / 100.0f));
        target.setHp(target.getHp() - damage);
        return damage;
    }

    void Character::dealHeal() {
        setHp(getHp() + static_cast<float>(m_hpRegen));
    }

    bool Character::moveRelative(int dx, int dy) {
        if (m_worldContext.expired()) {
            return false;
        }

        Position currentPos = getActorLocation();
        Position targetPos(currentPos.x + dx, currentPos.y + dy);

        return setActorLocation(targetPos);
    }
}
