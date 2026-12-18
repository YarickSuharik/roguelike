#include <Windows.h>
#include <cwchar>
#include <iostream>
#include <memory>
#include "menu.hpp"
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
        rl::MainMenuResult result = menu.showMainMenu();
        if (result == rl::MainMenuResult::Exit) {
            break;
        }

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

        gameWorld->runGame();
    }

    return 0;
}
