#pragma once
#include "i_move_behavior.hpp"

namespace rl {

    class RandomWalkBehavior : public IMoveBehavior {
    public:
        virtual bool makeStep(Character& character) override;
    };

}
