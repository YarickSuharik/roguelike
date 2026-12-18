#pragma once
#include "character.hpp"
#include <string>

namespace rl {

    class Enemy : public Character {
    private:
        int m_aggressionRadius = 10;
        bool m_dead = false;

    public:
        Enemy(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol);
        virtual ~Enemy() noexcept;

        bool onCollisionEvent() override;

        bool isDead() const;
        int getAggressionRadius() const;
        void setAggressionRadius(int radius);
    };

}
