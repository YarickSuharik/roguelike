#include "base_controller.hpp"
#include "character.hpp"

namespace rl {

    BaseController::BaseController() = default;

    BaseController::~BaseController() noexcept = default;

    void BaseController::possess(const std::weak_ptr<Character>& character) {
        m_possessedCharacter = character;
    }

    void BaseController::update() {
        auto character = m_possessedCharacter.lock();

        if (!character) return;

        for (int i = 0; i < character->getSteps() && !character->isDead(); ++i) {
            makeStep();
        }
    }

}
