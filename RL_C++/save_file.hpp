#pragma once

namespace rl {

    class Character;

    class SaveFile {
    public:
        static void load(Character& character);
        static void save(const Character& character);
    };

}
