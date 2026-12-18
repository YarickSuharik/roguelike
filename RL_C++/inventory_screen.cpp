#include "inventory_screen.hpp"
#include "character.hpp"
#include "inventory.hpp"
#include "item.hpp"
#include "menu_marker.hpp"
#include "world.hpp"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <algorithm>
#include <conio.h>
#include <cstdlib>
#include <iostream>

namespace rl {

    namespace {

        enum class Key {
            Up,
            Down,
            Escape,
            Other
        };

        Key readKey() {
            int key = _getch();

            if (key == 0 || key == 224) {
                int second = _getch();
                if (second == 72) return Key::Up;
                if (second == 80) return Key::Down;
                return Key::Other;
            }

            if (key == 27) return Key::Escape;
            return Key::Other;
        }

        void printSlot(int number, const char* label, const Item* item) {
            std::cout << number << " - " << label << ": " << (item ? item->getName() : "none") << "\n";
        }

    }

    void InventoryScreen::show(World& world, Character& character) {
        Inventory& inventory = character.getInventory();
        const std::size_t VISIBLE_ITEMS = 10;
        std::size_t selected = 0;
        std::size_t offset = 0;

        FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));

        while (true) {
            const auto& items = inventory.getItems();

            std::system("cls");
            printSlot(1, "Weapon", inventory.getWeapon());
            printSlot(2, "Armor", inventory.getArmor());
            printSlot(3, "Artifact", inventory.getArtifact(0));
            printSlot(4, "Artifact", inventory.getArtifact(1));
            printSlot(5, "Artifact", inventory.getArtifact(2));
            printSlot(6, "Artifact", inventory.getArtifact(3));
            std::cout << "------------------------\n";

            if (items.empty()) {
                std::cout << "Storage is empty\n";
            }
            else {
                if (selected < offset) {
                    offset = selected;
                }
                else if (selected >= offset + VISIBLE_ITEMS) {
                    offset = selected - VISIBLE_ITEMS + 1;
                }

                std::size_t end = std::min(items.size(), offset + VISIBLE_ITEMS);
                for (std::size_t i = offset; i < end; ++i) {
                    std::cout << selectionMarker(i == selected) << " " << items[i]->getName() << "\n";
                }
            }

            std::cout << "\nUp/Down - select, Esc - close\n";

            Key key = readKey();
            if (key == Key::Escape) {
                break;
            }

            if (items.empty()) {
                continue;
            }

            if (key == Key::Up) {
                selected = (selected + items.size() - 1) % items.size();
            }
            else if (key == Key::Down) {
                selected = (selected + 1) % items.size();
            }
        }

        world.refreshCamera();
    }

}
