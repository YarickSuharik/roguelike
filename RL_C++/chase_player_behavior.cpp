#include "chase_player_behavior.hpp"
#include "enemy.hpp"
#include "player_character.hpp"
#include "world.hpp"
#include <vector>

namespace rl {

    bool ChasePlayerBehavior::makeStep(Character& character) {
        Enemy* enemy = dynamic_cast<Enemy*>(&character);
        if (!enemy || enemy->isDead()) {
            return false;
        }

        auto world = character.getWorldContext().lock();
        if (!world) {
            return false;
        }

        auto player = world->getPlayerCharacter().lock();
        if (!player) {
            return false;
        }

        Position current = character.getActorLocation();
        Position target = player->getActorLocation();
        std::vector<Position> path = world->findPath(current, target);

        if (path.size() < 2) {
            return false;
        }

        int routeLength = static_cast<int>(path.size()) - 1;
        if (routeLength > enemy->getAggressionRadius()) {
            return false;
        }

        Position next = path[1];
        return character.moveRelative(next.x - current.x, next.y - current.y);
    }

}
