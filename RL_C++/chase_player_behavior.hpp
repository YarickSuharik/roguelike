#pragma once
#include "i_move_behavior.hpp"

namespace rl {

    class ChasePlayerBehavior : public IMoveBehavior {
    public:
        bool makeStep(Character& character) override;
        bool wouldMove(Character& character) const override;
    };

}
