#include "skeleton.hpp"
#include "ai_controller.hpp"
#include <memory>
#include <utility>

namespace rl {

    Skeleton::Skeleton(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol)
        : Character(std::move(name), startPos, worldContext, std::move(symbol)) {}

    void Skeleton::onSpawned() {
        setController(std::make_unique<AIController>());
    }

}
