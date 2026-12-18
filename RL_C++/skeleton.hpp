#pragma once
#include "character.hpp"
#include <string>

namespace rl {

    class Skeleton : public Character {
    public:
        Skeleton(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol);
        virtual ~Skeleton() noexcept = default;

        virtual void onSpawned() override;
    };

}
