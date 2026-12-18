#include "player_controller.hpp"
#include "character.hpp"
#include "inventory_screen.hpp"
#include "world.hpp"
#include <Windows.h>
#include <conio.h>

namespace rl {

    void PlayerController::makeStep() {
        auto character = m_possessedCharacter.lock();

        if (!character) return;

        FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));

        while (true) {
            int key = _getch();

            int dx = 0;
            int dy = 0;
            bool wantsToMove = false;

            if (key == 'i' || key == 'I') {
                if (auto world = character->getWorldContext().lock()) {
                    InventoryScreen::show(*character);
                    world->refreshCamera();
                }
                continue;
            }

            switch (key) {
            case 'q': case 'Q': dx = -1; dy = -1; wantsToMove = true; break;
            case 'w': case 'W': dx = 0; dy = -1; wantsToMove = true; break;
            case 'e': case 'E': dx = 1; dy = -1; wantsToMove = true; break;
            case 'a': case 'A': dx = -1; dy = 0; wantsToMove = true; break;
            case 'd': case 'D': dx = 1; dy = 0; wantsToMove = true; break;
            case 'z': case 'Z': dx = -1; dy = 1; wantsToMove = true; break;
            case 'x': case 'X': dx = 0; dy = 1; wantsToMove = true; break;
            case 'c': case 'C': dx = 1; dy = 1; wantsToMove = true; break;
            default: break;
            }

            if (wantsToMove && character->moveRelative(dx, dy)) {
                return;
            }
        }
    }

}
