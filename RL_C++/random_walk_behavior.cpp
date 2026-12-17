#include "random_walk_behavior.hpp"
#include "character.hpp"
#include <algorithm>
#include <array>
#include <random>

namespace rl {

    namespace {
        const int DIRECTION_COUNT = 8;
        const std::array<Position, DIRECTION_COUNT> DIRECTIONS = {
            Position(-1, -1), Position(0, -1), Position(1, -1), Position(-1, 0),
            Position(1, 0), Position(-1, 1), Position(0, 1), Position(1, 1)
        };

        std::mt19937& randomGenerator() {
            static std::mt19937 generator(std::random_device{}());
            return generator;
        }
    }

    RandomWalkBehavior::RandomWalkBehavior() = default;

    RandomWalkBehavior::~RandomWalkBehavior() = default;

    std::string RandomWalkBehavior::getName() const {
        return "random walk";
    }

    bool RandomWalkBehavior::makeStep(Character& character) {
        std::array<int, DIRECTION_COUNT> directions;
        for (int i = 0; i < DIRECTION_COUNT; ++i) {
            directions[i] = i;
        }

        std::shuffle(directions.begin(), directions.end(), randomGenerator());

        for (int direction : directions) {
            if (character.moveRelative(DIRECTIONS[direction].x, DIRECTIONS[direction].y)) {
                return true;
            }
        }

        return false;
    }

    std::unique_ptr<IMoveBehavior> RandomWalkBehavior::clone() const {
        return std::make_unique<RandomWalkBehavior>();
    }

}