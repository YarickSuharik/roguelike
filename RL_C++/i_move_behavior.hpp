#pragma once

namespace rl {

    class Character;

    class IMoveBehavior {
    public:
        virtual ~IMoveBehavior();

        virtual bool makeStep(Character& character) = 0;
        virtual bool wouldMove(Character& character) const;
    };

}
