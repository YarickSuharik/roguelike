#include "combat.hpp"
#include "enemy.hpp"
#include "menu_marker.hpp"
#include "player_character.hpp"
#include <Windows.h>
#include <conio.h>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

namespace rl {

    namespace {

        enum class Key {
            Up,
            Down,
            Enter,
            Other
        };

        const char* const DEATH_TITLE[] = {
            "█   █ ████  █   █  █    ████  █████       ████  █████  ███  ████ ",
            "█   █ █   █ █   █  █    █   █ █           █   █ █     █   █ █   █",
            " █ █  █   █ █   █       ████  ████        █   █ ████  █████ █   █",
            "  █   █   █ █   █       █  █  █           █   █ █     █   █ █   █",
            "  █   ████  ████        █   █ █████       ████  █████ █   █ ████ "
        };

        const char* const FALLBACK_ENEMY_ART[] = {
            "█████ █   █ █████ █   █ █   █",
            "█     ██  █ █     ██ ██ █   █",
            "████  █ █ █ ████  █ █ █  █ █ ",
            "█     █  ██ █     █   █   █  ",
            "█████ █   █ █████ █   █   █  "
        };

        std::string fallbackArt() {
            std::string art;
            for (const char* line : FALLBACK_ENEMY_ART) {
                art += line;
                art += "\n";
            }
            return art;
        }

        std::filesystem::path executableDirectory() {
            wchar_t buffer[32768];
            DWORD length = GetModuleFileNameW(nullptr, buffer, static_cast<DWORD>(std::size(buffer)));
            if (length == 0 || length == std::size(buffer)) {
                return {};
            }
            return std::filesystem::path(buffer).parent_path();
        }

        std::filesystem::path findArtFile(const std::string& fileName) {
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
                    std::filesystem::path candidate = directory / "RL_Data" / "Enemies" / fileName;
                    if (std::filesystem::is_regular_file(candidate, error) && !error) {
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

        std::string loadArt(const std::string& fileName) {
            std::filesystem::path path = findArtFile(fileName);
            if (path.empty()) {
                return fallbackArt();
            }

            std::ifstream file(path, std::ios::binary);
            if (!file.is_open()) {
                return fallbackArt();
            }

            return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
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
            return Key::Other;
        }

        void clearScreen() {
            std::system("cls");
        }

        void printScreen(const std::string& art, std::size_t selected) {
            clearScreen();
            std::cout << art;
            if (art.empty() || art.back() != '\n') {
                std::cout << "\n";
            }
            std::cout << "\n\n";
            std::cout << selectionMarker(selected == 0) << " " << "1 Kill enemy\n";
            std::cout << selectionMarker(selected == 1) << " " << "2 Die\n";
            std::cout << "\nUp/Down - select, Enter - confirm\n";
        }

        void showDeathScreen() {
            clearScreen();
            for (const char* line : DEATH_TITLE) {
                std::cout << line << "\n";
            }
            std::cout << "\nPress any key to continue.\n";
            _getch();
        }

    }

    CombatResult Combat::run(Enemy& enemy, PlayerCharacter& player) {
        std::string art = loadArt(enemy.getArtFileName());
        std::size_t selected = 0;

        FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));

        while (true) {
            printScreen(art, selected);

            Key key = readKey();
            if (key == Key::Up) {
                selected = (selected + 1) % 2;
            }
            else if (key == Key::Down) {
                selected = (selected + 1) % 2;
            }
            else if (key == Key::Enter) {
                if (selected == 0) {
                    player.getInventory() + enemy.getInventory();
                    return CombatResult::EnemyDefeated;
                }

                showDeathScreen();
                return CombatResult::PlayerDefeated;
            }
        }
    }

}
