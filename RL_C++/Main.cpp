#include <Windows.h>
#include <cwchar>
#include <iostream>
#include <memory>
#include "inventory_screen.hpp"
#include "menu.hpp"
#include "player_character.hpp"
#include "save_file.hpp"
#include "world.hpp"

namespace {

    void configureConsoleFont() {
        HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_FONT_INFOEX current{};
        current.cbSize = sizeof(current);

        if (!GetCurrentConsoleFontEx(output, FALSE, &current)) {
            return;
        }

        const wchar_t* fonts[] = { L"Cascadia Mono", L"Cascadia Code", L"Segoe UI Symbol" };

        for (const wchar_t* face : fonts) {
            CONSOLE_FONT_INFOEX candidate = current;
            wcscpy_s(candidate.FaceName, LF_FACESIZE, face);

            if (SetCurrentConsoleFontEx(output, FALSE, &candidate)) {
                return;
            }
        }
    }

}

int main() {
    SetConsoleOutputCP(65001);
    configureConsoleFont();

    rl::Menu menu;

    while (true) {
        auto profile = std::make_shared<rl::PlayerCharacter>(
            "Hero",
            rl::Position(0, 0),
            std::weak_ptr<rl::World>(),
            "@"
        );
        rl::SaveFile::load(*profile);
        profile->restoreHp();

        rl::MainMenuResult result = menu.showMainMenu();
        if (result == rl::MainMenuResult::Exit) {
            break;
        }

        if (result == rl::MainMenuResult::CheckStorage) {
            rl::InventoryScreen::show(*profile, false);
            continue;
        }

        rl::InventoryScreen::show(*profile, true);
        rl::SaveFile::save(*profile, profile->getInventory());

        std::optional<std::string> mapFileName = menu.showMapSelection();
        if (!mapFileName) {
            continue;
        }

        auto gameWorld = std::make_shared<rl::World>();
        if (!gameWorld->initializeMap(*mapFileName)) {
            std::cout << "Failed to load map data.\n";
            std::cin.get();
            continue;
        }

        std::shared_ptr<rl::PlayerCharacter> player = gameWorld->getPlayerCharacter().lock();
        if (!player) {
            continue;
        }

        rl::SaveFile::load(*player, false);
        player->restoreHp();
        gameWorld->runGame();

        if (gameWorld->wasExtracted()) {
            rl::SaveFile::save(*player, profile->getInventory(), &player->getInventory());
        }
        else if (player->isDead()) {
            rl::SaveFile::save(*profile, profile->getInventory(), nullptr, false);
        }
    }

    return 0;
}
