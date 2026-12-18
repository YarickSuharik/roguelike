#include "combat.hpp"
#include "enemy.hpp"
#include "equipment.hpp"
#include "inventory.hpp"
#include "menu_marker.hpp"
#include "player_character.hpp"
#include "world.hpp"
#include <Windows.h>
#include <algorithm>
#include <conio.h>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <random>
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

        struct CombatAction {
            std::string label;
            bool available = true;
            const Equipment* item = nullptr;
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

        bool canEscape(PlayerCharacter& player) {
            static std::mt19937 generator(std::random_device{}());
            std::uniform_int_distribution<int> distribution(0, 99);
            return distribution(generator) < player.getEscapeChance();
        }

        std::vector<CombatAction> buildActions(
            const PlayerCharacter& player,
            const std::vector<const Equipment*>& usedItems) {
            std::vector<CombatAction> actions;
            actions.push_back({ "Attack", true, nullptr });
            actions.push_back({ "Escape (" + std::to_string(player.getEscapeChance()) + "%)", true, nullptr });

            auto addItem = [&](const Equipment* item) {
                if (!item) {
                    return;
                }

                bool hasAbility = item->hasAbility();
                bool used = std::find(usedItems.begin(), usedItems.end(), item) != usedItems.end();
                bool enoughAP = hasAbility && item->getAbilityActionPoints() <= player.getActionPoints();
                std::string label = item->getName();
                if (hasAbility) {
                    label += " (" + std::to_string(item->getAbilityActionPoints()) + " AP)";
                }

                actions.push_back({ label, hasAbility && enoughAP && !used, item });
            };

            const Inventory& inventory = player.getInventory();
            addItem(inventory.getWeapon());
            addItem(inventory.getArmor());
            for (std::size_t i = 0; i < 4; ++i) {
                addItem(inventory.getArtifact(i));
            }

            return actions;
        }

        void printScreen(const std::string& art, const Enemy& enemy,
                         const PlayerCharacter& player,
                         const std::vector<CombatAction>& actions,
                         std::size_t selected) {
            clearScreen();
            std::cout << art;
            if (art.empty() || art.back() != '\n') {
                std::cout << "\n";
            }
            std::cout << "\n\n";
            std::cout << "Player HP: " << player.getHp() << "/" << player.getMaxHp()
                      << "  HP_regen: " << player.getHpRegen()
                      << "  DMG: " << player.getDamage()
                      << "  Armor: " << player.getArmor()
                      << "  AP: " << player.getActionPoints() << "/" << player.getMaxActionPoints() << "\n";
            std::cout << "Enemy  HP: " << enemy.getHp() << "/" << enemy.getMaxHp()
                      << "  HP_regen: " << enemy.getHpRegen()
                      << "  DMG: " << enemy.getDamage()
                      << "  Armor: " << enemy.getArmor()
                      << "  AP: " << enemy.getActionPoints() << "/" << enemy.getMaxActionPoints() << "\n\n";

            for (std::size_t i = 0; i < actions.size(); ++i) {
                std::cout << selectionMarker(i == selected, actions[i].available)
                          << " " << actions[i].label << "\n";
            }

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

        FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));

        while (true) {
            player.restoreActionPoints();
            std::vector<const Equipment*> usedItems;
            std::size_t selected = 0;
            bool roundEnded = false;

            while (!roundEnded) {
                std::vector<CombatAction> actions = buildActions(player, usedItems);
                printScreen(art, enemy, player, actions, selected);

                Key key = readKey();
                if (key == Key::Up) {
                    selected = (selected + actions.size() - 1) % actions.size();
                    continue;
                }
                if (key == Key::Down) {
                    selected = (selected + 1) % actions.size();
                    continue;
                }
                if (key != Key::Enter || !actions[selected].available) {
                    continue;
                }

                if (selected == 0) {
                    player.dealDamage(enemy);
                    roundEnded = true;
                }
                else if (selected == 1) {
                    if (canEscape(player)) {
                        if (auto world = player.getWorldContext().lock()) {
                            world->refreshCamera();
                        }
                        return CombatResult::Escaped;
                    }

                    player.setActionPoints(0);
                    roundEnded = true;
                }
                else {
                    const Equipment* item = actions[selected].item;
                    player.setActionPoints(player.getActionPoints() - item->getAbilityActionPoints());
                    usedItems.push_back(item);
                    item->activateAbility(player, enemy);

                    if (player.getHp() <= 0.0f) {
                        showDeathScreen();
                        return CombatResult::PlayerDefeated;
                    }

                    if (enemy.getHp() <= 0.0f) {
                        player.getInventory() + enemy.getInventory();
                        return CombatResult::EnemyDefeated;
                    }
                }
            }

            if (player.getHp() <= 0.0f) {
                showDeathScreen();
                return CombatResult::PlayerDefeated;
            }

            if (enemy.getHp() <= 0.0f) {
                player.getInventory() + enemy.getInventory();
                return CombatResult::EnemyDefeated;
            }

            enemy.dealDamage(player);
            if (player.getHp() <= 0.0f) {
                showDeathScreen();
                return CombatResult::PlayerDefeated;
            }

            player.dealHeal();
            enemy.dealHeal();
        }
    }

}
