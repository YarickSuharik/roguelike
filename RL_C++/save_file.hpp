#pragma once

namespace rl {

    class Character;
    class Inventory;

    class SaveFile {
    public:
        static void load(Character& character, bool loadStorage = true);
        static void save(
            const Character& character,
            const Inventory& storage,
            const Inventory* extraStorage = nullptr,
            bool saveEquipment = true
        );
    };

}
