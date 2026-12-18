#include "inventory_screen.hpp"
#include "character.hpp"
#include "inventory.hpp"
#include "item.hpp"
#include "menu_marker.hpp"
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
            Enter,
            One,
            Two,
            Three,
            Four,
            Five,
            Six,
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
            if (key == 13) return Key::Enter;
            if (key >= '1' && key <= '6') {
                return static_cast<Key>(static_cast<int>(Key::One) + (key - '1'));
            }
            return Key::Other;
        }

        void printSlot(int number, const char* label, const Item* item) {
            std::cout << number << " - " << label << ": " << (item ? item->getName() : "none") << "\n";
        }

    }

    void InventoryScreen::show(Character& character, bool allowEditing) {
        Inventory& inventory = character.getInventory();
        const std::size_t VISIBLE_ITEMS = 10;
        std::size_t selected = 0;
        std::size_t offset = 0;

        FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));

        while (true) {
            const auto& items = inventory.getItems();

            std::system("cls");
            std::cout << "HP: " << character.getHp() << "/" << character.getMaxHp()
                      << "  HP_regen: " << character.getHpRegen()
                      << "  DMG: " << character.getDamage()
                      << "  Armor: " << character.getArmor()
                      << "  AP: " << character.getActionPoints() << "/" << character.getMaxActionPoints()
                      << "  Escape: " << character.getEscapeChance() << "%"
                      << "  Steps: " << character.getSteps() << "\n\n";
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
                if (selected >= items.size()) {
                    selected = items.size() - 1;
                }

                if (selected < offset) {
                    offset = selected;
                }
                else if (selected >= offset + VISIBLE_ITEMS) {
                    offset = selected - VISIBLE_ITEMS + 1;
                }

                std::size_t end = std::min(items.size(), offset + VISIBLE_ITEMS);
                for (std::size_t i = offset; i < end; ++i) {
                    std::cout << selectionMarker(i == selected, allowEditing && character.canEquipItem(i))
                              << " " << items[i]->getName() << "\n";
                }
            }

            if (allowEditing) {
                std::cout << "\nUp/Down - select, Enter - equip, 1-6 - unequip, Esc - close\n";
            }
            else {
                std::cout << "\nUp/Down - select, Esc - close\n";
            }

            Key key = readKey();
            if (key == Key::Escape) {
                break;
            }

            if (allowEditing && key == Key::One) {
                character.unequipWeapon();
                continue;
            }
            if (allowEditing && key == Key::Two) {
                character.unequipArmor();
                continue;
            }
            if (allowEditing && (key == Key::Three || key == Key::Four || key == Key::Five || key == Key::Six)) {
                int artifactIndex = static_cast<int>(key) - static_cast<int>(Key::Three);
                character.unequipArtifact(static_cast<std::size_t>(artifactIndex));
                continue;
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
            else if (allowEditing && key == Key::Enter) {
                character.equipItem(selected);
            }
        }
    }

}
