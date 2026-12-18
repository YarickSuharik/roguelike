#include "chase_player_behavior.hpp"
#include "enemy.hpp"
#include "player_character.hpp"
#include "world.hpp"
#include <optional>
#include <vector>

namespace rl {

    namespace {

        std::optional<Position> findNextPosition(Character& character) {
        Enemy* enemy = dynamic_cast<Enemy*>(&character);
        if (!enemy || enemy->isDead()) {
            return std::nullopt;
        }

        auto world = character.getWorldContext().lock();
        if (!world) {
            return std::nullopt;
        }

        auto player = world->getPlayerCharacter().lock();
        if (!player) {
            return std::nullopt;
        }

        Position current = character.getActorLocation();
        Position target = player->getActorLocation();
        std::vector<Position> path = world->findPath(current, target);

        if (path.size() < 2) {
            return std::nullopt;
        }

        int routeLength = static_cast<int>(path.size()) - 1;
        if (routeLength > enemy->getAggressionRadius()) {
            return std::nullopt;
        }

            return path[1];
        }

    }

    bool ChasePlayerBehavior::wouldMove(Character& character) const {
        return findNextPosition(character).has_value();
    }

    bool ChasePlayerBehavior::makeStep(Character& character) {
        auto next = findNextPosition(character);
        if (!next) {
            return false;
        }

        Position current = character.getActorLocation();
        return character.moveRelative(next->x - current.x, next->y - current.y);
    }

}
