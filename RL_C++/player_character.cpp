#include "player_character.hpp"
#include "combat.hpp"
#include "enemy.hpp"
#include "player_controller.hpp"
#include <memory>
#include <utility>

namespace rl {

    PlayerCharacter::PlayerCharacter(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol)
        : Character(std::move(name), startPos, worldContext, std::move(symbol)) {
        setDamage(4);
    }

    void PlayerCharacter::onSpawned() {
        setController(std::make_unique<PlayerController>());
    }

    bool PlayerCharacter::onCollisionEvent(Actor* other) {
        if (m_dead) {
            return true;
        }

        Enemy* enemy = dynamic_cast<Enemy*>(other);
        if (!enemy || enemy->isDead()) {
            return true;
        }

        CombatResult result = Combat::run(*enemy, *this);
        if (result == CombatResult::EnemyDefeated) {
            enemy->kill();
        }
        else if (result == CombatResult::PlayerDefeated) {
            die();
        }

        return true;
    }

    bool PlayerCharacter::isDead() const {
        return m_dead;
    }

    void PlayerCharacter::die() {
        m_dead = true;
    }

}
