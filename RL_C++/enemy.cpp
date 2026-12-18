#include "enemy.hpp"
#include "ai_controller.hpp"
#include "combat.hpp"
#include "item_factory.hpp"
#include "player_character.hpp"
#include <utility>
#include <random>

namespace rl {

    Enemy::Enemy(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol)
        : Character(std::move(name), startPos, worldContext, std::move(symbol)) {}

    void Enemy::onSpawned() {
        setController(std::make_unique<AIController>());
    }

    void Enemy::initializeRandomItems() {
        fillWithRandomItems(getInventory());

        static std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<int> chance(0, 99);

        while (!getInventory().getItems().empty()) {
            if (chance(generator) >= 25) {
                break;
            }

            std::uniform_int_distribution<std::size_t> indexDistribution(
                0,
                getInventory().getItems().size() - 1
            );

            if (!equipItem(indexDistribution(generator))) {
                break;
            }
        }
    }

    Enemy::~Enemy() noexcept = default;

    bool Enemy::onCollisionEvent(Actor* other) {
        if (m_dead) {
            return false;
        }

        PlayerCharacter* player = dynamic_cast<PlayerCharacter*>(other);
        if (!player) {
            return true;
        }

        CombatResult result = Combat::run(*this, *player);
        if (result == CombatResult::EnemyDefeated) {
            m_dead = true;
            return false;
        }

        if (result == CombatResult::PlayerDefeated) {
            player->die();
        }

        return true;
    }

    std::string Enemy::getArtFileName() const {
        return getActorName() + ".txt";
    }

    bool Enemy::isDead() const {
        return m_dead;
    }

    void Enemy::kill() {
        m_dead = true;
    }

    int Enemy::getAggressionRadius() const {
        return m_aggressionRadius;
    }

    void Enemy::setAggressionRadius(int radius) {
        m_aggressionRadius = radius < 0 ? 0 : radius;
    }

}
