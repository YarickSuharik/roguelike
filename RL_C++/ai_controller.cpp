#include "ai_controller.hpp"
#include "character.hpp"
#include "random_walk_behavior.hpp"
#include <iostream>
#include <stdexcept>
#include <utility>

namespace rl {

    AIController::AIController()
        : BaseController(), m_behavior(std::make_unique<RandomWalkBehavior>()) {
        std::cout << "[AIController] Constructor\n";
    }

    AIController::~AIController() noexcept {
        std::cout << "[AIController] Destructor\n";
    }

    void AIController::makeStep() {
        auto character = m_possessedCharacter.lock();

        if (!character) return;

        if (!m_behavior) return;

        m_behavior->makeStep(*character);
    }

    std::unique_ptr<BaseController> AIController::clone() const {
        auto copy = std::make_unique<AIController>();

        if (m_behavior) {
            copy->m_behavior = m_behavior->clone();
        }

        return copy;
    }

    std::string AIController::describe() const {
        return "AIController -> " + getBehaviorName();
    }

    std::string AIController::getTypeName() const {
        return "AIController";
    }

    void AIController::setMoveBehavior(std::unique_ptr<IMoveBehavior> behavior) {
        if (!behavior) {
            throw std::invalid_argument("move behavior is null");
        }

        m_behavior = std::move(behavior);
    }

    std::string AIController::getBehaviorName() const {
        return m_behavior ? m_behavior->getName() : std::string("none");
    }

}