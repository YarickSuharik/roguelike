#pragma once
#include <memory>
#include <string>

namespace rl {

    class Character;

    class IMoveBehavior {
    public:
        virtual ~IMoveBehavior();

        virtual std::string getName() const = 0;
        virtual bool makeStep(Character& character) = 0;
        virtual std::unique_ptr<IMoveBehavior> clone() const = 0;
    };

}