#pragma once
#include "i_move_behavior.hpp"

namespace rl {

    class ChasePlayerBehavior : public IMoveBehavior {
    public:
        ChasePlayerBehavior();
        virtual ~ChasePlayerBehavior();

        virtual std::string getName() const override;
        virtual bool makeStep(Character& character) override;
        virtual std::unique_ptr<IMoveBehavior> clone() const override;
    };

}