#pragma once
#include "actor.hpp"
#include <string>

namespace rl {

    class Extraction : public Actor {
    public:
        Extraction(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol);

        bool onCollisionEvent(Actor* other) override;
    };

}
