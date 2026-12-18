#include "i_move_behavior.hpp"

namespace rl {

    IMoveBehavior::~IMoveBehavior() = default;

    bool IMoveBehavior::wouldMove(Character&) const {
        return false;
    }

}
