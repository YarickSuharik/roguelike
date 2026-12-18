#pragma once
#include "character.hpp"
#include <string>

namespace rl {

    class PlayerCharacter : public Character {
    private:
        bool m_dead = false;

    public:
        PlayerCharacter(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol);

        virtual void onSpawned() override;
        bool onCollisionEvent(Actor* other) override;

        bool isDead() const override;
        void die();
    };

}
