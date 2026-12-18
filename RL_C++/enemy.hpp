#pragma once
#include "character.hpp"
#include <string>

namespace rl {

    class Enemy : public Character {
    public:
        Enemy(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol);
        virtual ~Enemy() noexcept;
    };

}
