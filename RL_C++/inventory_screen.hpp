#pragma once

namespace rl {

    class Character;
    class World;

    class InventoryScreen {
    public:
        static void show(World& world, Character& character);
    };

}
