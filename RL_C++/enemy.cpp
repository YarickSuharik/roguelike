#include "enemy.hpp"
#include <utility>

namespace rl {

    Enemy::Enemy(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol)
        : Character(std::move(name), startPos, worldContext, std::move(symbol)) {}

    Enemy::~Enemy() noexcept = default;

}
