#include "ai_controller.hpp"
#include "character.hpp"
#include "chase_player_behavior.hpp"

namespace rl {

    AIController::AIController()
        : BaseController(), m_behavior(std::make_unique<ChasePlayerBehavior>()) {}

    AIController::~AIController() noexcept = default;

    bool AIController::wouldMove() const {
        auto character = m_possessedCharacter.lock();
        return character && m_behavior && m_behavior->wouldMove(*character);
    }

    void AIController::makeStep() {
        auto character = m_possessedCharacter.lock();

        if (!character) return;

        if (!m_behavior) return;

        m_behavior->makeStep(*character);
    }

}
