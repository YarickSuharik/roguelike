#pragma once
#include <memory>
#include <string>

namespace rl {

    class IMoveBehavior;

    class IConfigurable {
    public:
        virtual ~IConfigurable();

        virtual void setMoveBehavior(std::unique_ptr<IMoveBehavior> behavior) = 0;
        virtual std::string getBehaviorName() const = 0;
    };

}