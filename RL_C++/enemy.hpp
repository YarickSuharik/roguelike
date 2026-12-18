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

        void onSpawned() override;
        bool onCollisionEvent(Actor* other) override;
        virtual std::string getArtFileName() const;

        void initializeRandomItems();

        bool isDead() const override;
        void kill();
        int getAggressionRadius() const;
        void setAggressionRadius(int radius);
    };

}
