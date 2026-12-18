#pragma once
#include <optional>
#include <string>
#include <vector>

namespace rl {

    enum class MainMenuResult {
        BeginRun,
        CheckStorage,
        Exit
    };

    struct MapEntry {
        std::string fileName;
        std::string name;
        char difficulty;
    };

    class Menu {
    public:
        MainMenuResult showMainMenu();
        std::optional<std::string> showMapSelection();

    private:
        std::vector<MapEntry> loadMaps() const;
        void printTitle() const;
        void printMainMenuItem(std::size_t index, std::size_t selected, const std::string& label) const;
        void clearScreen() const;
        void flushInput() const;
    };

}
