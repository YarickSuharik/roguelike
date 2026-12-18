#include "extraction.hpp"
#include "player_character.hpp"
#include "world.hpp"
#include <utility>

namespace rl {

    Extraction::Extraction(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol)
        : Actor(std::move(name), startPos, worldContext, std::move(symbol)) {}

    bool Extraction::onCollisionEvent(Actor* other) {
        PlayerCharacter* player = dynamic_cast<PlayerCharacter*>(other);
        if (!player) {
            return true;
        }

        if (auto world = player->getWorldContext().lock()) {
            world->requestExtract();
        }

        return false;
    }

}
