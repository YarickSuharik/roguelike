#include "enemy.hpp"
#include <utility>

namespace rl {

    Enemy::Enemy(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol)
        : Character(std::move(name), startPos, worldContext, std::move(symbol)) {}

    Enemy::~Enemy() noexcept = default;

    bool Enemy::onCollisionEvent() {
        m_dead = true;
        return false;
    }

    bool Enemy::isDead() const {
        return m_dead;
    }

    int Enemy::getAggressionRadius() const {
        return m_aggressionRadius;
    }

    void Enemy::setAggressionRadius(int radius) {
        m_aggressionRadius = radius < 0 ? 0 : radius;
    }

}
