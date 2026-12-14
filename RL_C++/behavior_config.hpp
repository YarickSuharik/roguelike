#pragma once
#include <memory>
#include <string>

namespace rl {

    class IConfigurable;
    class IMoveBehavior;

    std::unique_ptr<IMoveBehavior> createBehavior(const std::string& behaviorName);
    void applyBehavior(IConfigurable& controller, const std::string& behaviorName);

}