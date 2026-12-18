#include "menu.hpp"
#include "menu_marker.hpp"
#include <Windows.h>
#include <algorithm>
#include <conio.h>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <iterator>
#include <tuple>
#include <utility>

namespace rl {

    namespace {

        enum class Key {
            Up,
            Down,
            Enter,
            Escape,
            Other
        };

        const char* const TITLE[] = {
            "████  ████  ████  █   █ █████ █     █████ █   █ █████",
            "█   █ █   █ █     █   █ █     █       █   █  █  █    ",
            "████  █   █ █  ██ █   █ ████  █       █   ███   ████ ",
            "█  █  █   █ █   █ █   █ █     █       █   █  █  █    ",
            "█   █ ████  ████  ████  █████ █████ █████ █   █ █████"
        };

        std::filesystem::path executableDirectory() {
            wchar_t buffer[32768];
            DWORD length = GetModuleFileNameW(nullptr, buffer, static_cast<DWORD>(std::size(buffer)));
            if (length == 0 || length == std::size(buffer)) {
                return {};
            }
            return std::filesystem::path(buffer).parent_path();
        }

        std::filesystem::path findMapDirectory() {
            std::vector<std::filesystem::path> starts;
            std::filesystem::path exeDir = executableDirectory();
            if (!exeDir.empty()) {
                starts.push_back(exeDir);
            }

            std::error_code error;
            std::filesystem::path current = std::filesystem::current_path(error);
            if (!error) {
                starts.push_back(current);
            }

            for (const std::filesystem::path& start : starts) {
                std::filesystem::path directory = start;
                for (int depth = 0; depth < 6 && !directory.empty(); ++depth) {
                    std::filesystem::path candidate = directory / "RL_Data" / "maps";
                    if (std::filesystem::is_directory(candidate, error) && !error) {
                        return candidate;
                    }
                    error.clear();
                    std::filesystem::path parent = directory.parent_path();
                    if (parent == directory) {
                        break;
                    }
                    directory = parent;
                }
            }

            return {};
        }

        std::string difficultyName(char difficulty) {
            switch (difficulty) {
            case 'E': return "Easy";
            case 'M': return "Medium";
            case 'H': return "Hard";
            default: return "Unknown";
            }
        }

        int difficultyOrder(char difficulty) {
            switch (difficulty) {
            case 'E': return 0;
            case 'M': return 1;
            case 'H': return 2;
            default: return 3;
            }
        }

        Key readKey() {
            int key = _getch();

            if (key == 0 || key == 224) {
                int second = _getch();
                if (second == 72) return Key::Up;
                if (second == 80) return Key::Down;
                return Key::Other;
            }

            if (key == 13) return Key::Enter;
            if (key == 27) return Key::Escape;
            return Key::Other;
        }

    }

    std::vector<MapEntry> Menu::loadMaps() const {
        std::vector<MapEntry> maps;
        std::filesystem::path mapDirectory = findMapDirectory();
        if (mapDirectory.empty()) {
            return maps;
        }

        std::error_code error;
        for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(mapDirectory, error)) {
            if (error) {
                break;
            }
            if (!entry.is_regular_file() || entry.path().extension() != ".txt") {
                continue;
            }

            std::string stem = entry.path().stem().string();
            if (stem.size() < 5 || stem[0] != '[' || stem[2] != ']' || stem[3] != '-') {
                continue;
            }

            char difficulty = stem[1];
            if (difficulty != 'E' && difficulty != 'M' && difficulty != 'H') {
                continue;
            }

            std::string name = stem.substr(4);
            if (name.empty()) {
                continue;
            }

            maps.push_back({ entry.path().filename().string(), std::move(name), difficulty });
        }

        std::sort(maps.begin(), maps.end(), [](const MapEntry& left, const MapEntry& right) {
            return std::make_tuple(difficultyOrder(left.difficulty), left.name) <
                   std::make_tuple(difficultyOrder(right.difficulty), right.name);
        });

        return maps;
    }

    void Menu::printTitle() const {
        for (const char* line : TITLE) {
            std::cout << line << "\n";
        }
    }

    void Menu::printMainMenuItem(std::size_t index, std::size_t selected, const std::string& label) const {
        std::cout << selectionMarker(index == selected) << " " << label << "\n";
    }

    void Menu::clearScreen() const {
        std::system("cls");
    }

    void Menu::flushInput() const {
        FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
    }

    MainMenuResult Menu::showMainMenu() {
        std::size_t selected = 0;
        const std::size_t itemCount = 2;

        flushInput();

        while (true) {
            clearScreen();
            printTitle();
            std::cout << "\n";
            printMainMenuItem(0, selected, "1 Begin run");
            printMainMenuItem(1, selected, "2 Check Storage");
            std::cout << "\nUp/Down - select, Enter - confirm, Esc - exit\n";

            Key key = readKey();
            if (key == Key::Escape) {
                return MainMenuResult::Exit;
            }
            if (key == Key::Up) {
                selected = (selected + itemCount - 1) % itemCount;
            }
            else if (key == Key::Down) {
                selected = (selected + 1) % itemCount;
            }
            else if (key == Key::Enter && selected == 0) {
                return MainMenuResult::BeginRun;
            }
            else if (key == Key::Enter && selected == 1) {
                return MainMenuResult::CheckStorage;
            }
        }
    }

    std::optional<std::string> Menu::showMapSelection() {
        std::vector<MapEntry> maps = loadMaps();
        if (maps.empty()) {
            clearScreen();
            printTitle();
            std::cout << "\nNo map files found in RL_Data/maps.\n";
            std::cout << "Press any key to return.\n";
            _getch();
            return std::nullopt;
        }

        std::size_t selected = 0;
        flushInput();

        while (true) {
            clearScreen();
            printTitle();
            std::cout << "\n";

            for (std::size_t i = 0; i < maps.size(); ++i) {
                const MapEntry& map = maps[i];
                std::cout << selectionMarker(i == selected) << " "
                          << difficultyName(map.difficulty) << " - " << map.name << "\n";
            }

            std::cout << "\nUp/Down - select, Enter - start, Esc - back\n";

            Key key = readKey();
            if (key == Key::Escape) {
                return std::nullopt;
            }
            if (key == Key::Up) {
                selected = (selected + maps.size() - 1) % maps.size();
            }
            else if (key == Key::Down) {
                selected = (selected + 1) % maps.size();
            }
            else if (key == Key::Enter) {
                return maps[selected].fileName;
            }
        }
    }

}
