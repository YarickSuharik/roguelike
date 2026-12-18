#include "ai_controller.hpp"
#include "character.hpp"
#include "random_walk_behavior.hpp"

namespace rl {

    AIController::AIController()
        : BaseController(), m_behavior(std::make_unique<RandomWalkBehavior>()) {}

    AIController::~AIController() noexcept = default;

    void AIController::makeStep() {
        auto character = m_possessedCharacter.lock();

        if (!character) return;

        if (!m_behavior) return;

        m_behavior->makeStep(*character);
    }

}
