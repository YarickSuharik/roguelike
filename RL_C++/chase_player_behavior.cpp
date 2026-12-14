#include "chase_player_behavior.hpp"
#include "character.hpp"
#include "player_character.hpp"
#include "world.hpp"

namespace rl {

    ChasePlayerBehavior::ChasePlayerBehavior() = default;

    ChasePlayerBehavior::~ChasePlayerBehavior() = default;

    std::string ChasePlayerBehavior::getName() const {
        return "chase player";
    }

    bool ChasePlayerBehavior::makeStep(Character& character) {
        auto world = character.getWorldContext().lock();

        if (!world) {
            return false;
        }

        auto player = world->getPlayerCharacter().lock();

        if (!player) {
            return false;
        }

        Position target = player->getActorLocation();
        Position current = character.getActorLocation();

        int dx = (target.x > current.x) - (target.x < current.x);
        int dy = (target.y > current.y) - (target.y < current.y);

        if (dx == 0 && dy == 0) {
            return false;
        }

        if (character.moveRelative(dx, dy)) {
            return true;
        }

        if (dx != 0 && character.moveRelative(dx, 0)) {
            return true;
        }

        if (dy != 0 && character.moveRelative(0, dy)) {
            return true;
        }

        return false;
    }

    std::unique_ptr<IMoveBehavior> ChasePlayerBehavior::clone() const {
        return std::make_unique<ChasePlayerBehavior>();
    }

}