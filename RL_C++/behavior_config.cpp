#include "behavior_config.hpp"
#include "chase_player_behavior.hpp"
#include "i_configurable.hpp"
#include "random_walk_behavior.hpp"
#include <stdexcept>

namespace rl {

    namespace {
        const char* RANDOM_WALK = "random";
        const char* CHASE_PLAYER = "chase";
    }

    std::unique_ptr<IMoveBehavior> createBehavior(const std::string& behaviorName) {
        if (behaviorName == RANDOM_WALK) {
            return std::make_unique<RandomWalkBehavior>();
        }

        if (behaviorName == CHASE_PLAYER) {
            return std::make_unique<ChasePlayerBehavior>();
        }

        throw std::invalid_argument("unknown behavior: " + behaviorName);
    }

    // работает только с интерфейсом: конкретный класс контроллера неизвестен
    void applyBehavior(IConfigurable& controller, const std::string& behaviorName) {
        controller.setMoveBehavior(createBehavior(behaviorName));
    }

}