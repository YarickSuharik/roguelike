#pragma once
#include "enemy.hpp"
#include <string>

namespace rl {

    class Skeleton : public Enemy {
    public:
        Skeleton(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol);
        virtual ~Skeleton() noexcept = default;

        virtual void onSpawned() override;
    };

}
