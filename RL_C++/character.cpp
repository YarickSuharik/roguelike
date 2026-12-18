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

    int Character::getMaxActionPoints() const {
        return m_maxActionPoints;
    }

    int Character::getActionPoints() const {
        return m_actionPoints;
    }

    int Character::getEscapeChance() const {
        return m_escapeChance;
    }

    int Character::getSteps() const {
        return m_steps;
    }

    void Character::setMaxHp(int maxHp) {
        m_maxHp = std::max(1, maxHp);
    }

    void Character::setHp(float hp) {
        m_hp = std::clamp(hp, 0.0f, static_cast<float>(m_maxHp));
    }

    void Character::setHpRegen(int hpRegen) {
        m_hpRegen = std::max(0, hpRegen);
    }

    void Character::setDamage(int damage) {
        m_damage = std::max(0, damage);
    }

    void Character::setArmor(int armor) {
        m_armor = std::clamp(armor, 0, 100);
    }

    void Character::setActionPoints(int actionPoints) {
        m_actionPoints = std::clamp(actionPoints, 0, m_maxActionPoints);
    }

    void Character::restoreActionPoints() {
        m_actionPoints = m_maxActionPoints;
    }

    void Character::setEscapeChance(int chance) {
        m_escapeChance = std::clamp(chance, 0, 100);
    }

    void Character::setSteps(int steps) {
        m_steps = std::max(1, steps);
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

    void Character::restoreHp() {
        setHp(static_cast<float>(m_maxHp));
    }

    void Character::addItemBonuses(const Equipment& equipment) {
        m_maxHp = std::max(1, m_maxHp + equipment.getMaxHpBonus());
        m_hpRegen += equipment.getHpRegenBonus();
        m_damage += equipment.getDamageBonus();
        m_armor = std::clamp(m_armor + equipment.getArmorBonus(), 0, 100);
        m_maxActionPoints = std::max(0, m_maxActionPoints + equipment.getActionPointsBonus());
        m_actionPoints += equipment.getActionPointsBonus();
        m_actionPoints = std::clamp(m_actionPoints, 0, m_maxActionPoints);
        m_escapeChance = std::clamp(m_escapeChance + equipment.getEscapeChanceBonus(), 0, 100);
        m_steps = std::max(1, m_steps + equipment.getStepsBonus());
        setHp(m_hp);
    }

    void Character::removeItemBonuses(const Equipment& equipment) {
        m_maxHp = std::max(1, m_maxHp - equipment.getMaxHpBonus());
        m_hpRegen -= equipment.getHpRegenBonus();
        m_damage -= equipment.getDamageBonus();
        m_armor = std::clamp(m_armor - equipment.getArmorBonus(), 0, 100);
        m_maxActionPoints = std::max(0, m_maxActionPoints - equipment.getActionPointsBonus());
        m_actionPoints -= equipment.getActionPointsBonus();
        m_actionPoints = std::clamp(m_actionPoints, 0, m_maxActionPoints);
        m_escapeChance = std::clamp(m_escapeChance - equipment.getEscapeChanceBonus(), 0, 100);
        m_steps = std::max(1, m_steps - equipment.getStepsBonus());
        setHp(m_hp);
    }

    bool Character::equipItem(std::size_t index) {
        return m_inventory.equipItem(index, *this);
    }

    bool Character::unequipWeapon() {
        return m_inventory.unequipWeapon(*this);
    }

    bool Character::unequipArmor() {
        return m_inventory.unequipArmor(*this);
    }

    bool Character::unequipArtifact(std::size_t index) {
        return m_inventory.unequipArtifact(index, *this);
    }

    bool Character::canEquipItem(std::size_t index) const {
        return m_inventory.canEquipItem(index);
    }

    bool Character::isDead() const {
        return false;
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
