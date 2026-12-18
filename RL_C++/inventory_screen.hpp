#pragma once

namespace rl {

    class Character;

    class InventoryScreen {
    public:
        static void show(Character& character, bool allowEditing = true);
    };

}
