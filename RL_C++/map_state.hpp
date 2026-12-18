#pragma once
#include <memory>
#include <string>
#include <vector>

namespace rl {

    class Actor;
    class Character;

    struct MapState {
        std::vector<std::string> tileMap;
        int width = 0;
        int height = 0;
        std::vector<std::shared_ptr<Actor>> actors;
        std::vector<std::shared_ptr<Character>> characters;
    };

}
