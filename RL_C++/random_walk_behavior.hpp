#pragma once
#include "i_move_behavior.hpp"

namespace rl {

    class RandomWalkBehavior : public IMoveBehavior {
    public:
        RandomWalkBehavior();
        virtual ~RandomWalkBehavior();

        virtual std::string getName() const override;
        virtual bool makeStep(Character& character) override;
        virtual std::unique_ptr<IMoveBehavior> clone() const override;
    };

}