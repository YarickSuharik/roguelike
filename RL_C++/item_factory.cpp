#include "item_factory.hpp"
#include "armor.hpp"
#include "artifact.hpp"
#include "character.hpp"
#include "equipment.hpp"
#include "inventory.hpp"
#include "treasure.hpp"
#include "trinket.hpp"
#include "weapon.hpp"
#include <Windows.h>
#include <iterator>
#include <array>
#include <filesystem>
#include <fstream>
#include <memory>
#include <functional>
#include <random>
#include <string>
#include <vector>

namespace rl {

    namespace {

        enum class ItemKind {
            Artifact,
            Weapon,
            Armor,
            Trinket,
            Treasure
        };

        struct ItemTemplate {
            std::string name;
            ItemKind kind;
            int maxHpBonus = 0;
            int hpRegenBonus = 0;
            int damageBonus = 0;
            int armorBonus = 0;
            int actionPointsBonus = 0;
            int escapeChanceBonus = 0;
            int stepsBonus = 0;
            std::string ability;
            int abilityActionPoints = 0;
        };

        std::mt19937& randomGenerator() {
            static std::mt19937 generator(std::random_device{}());
            return generator;
        }

        std::filesystem::path executableDirectory() {
            wchar_t buffer[32768];
            DWORD length = GetModuleFileNameW(nullptr, buffer, static_cast<DWORD>(std::size(buffer)));
            if (length == 0 || length == std::size(buffer)) {
                return {};
            }
            return std::filesystem::path(buffer).parent_path();
        }

        std::filesystem::path findItemsDirectory() {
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
                    std::filesystem::path candidate = directory / "RL_Data" / "Items";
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

        bool parseItemFile(const std::filesystem::path& path, const std::string& folderName, ItemTemplate& item) {
            std::ifstream file(path);
            if (!file.is_open()) {
                return false;
            }

            if (folderName == "Artifacts") {
                item.kind = ItemKind::Artifact;
            }
            else if (folderName == "Weapons") {
                item.kind = ItemKind::Weapon;
            }
            else if (folderName == "Armors") {
                item.kind = ItemKind::Armor;
            }
            else if (folderName == "Trinkets") {
                item.kind = ItemKind::Trinket;
            }
            else if (folderName == "Treasures") {
                item.kind = ItemKind::Treasure;
            }
            else {
                return false;
            }

            std::string line;
            while (std::getline(file, line)) {
                if (!line.empty() && line.back() == '\r') {
                    line.pop_back();
                }

                std::size_t separator = line.find('=');
                if (separator == std::string::npos) {
                    continue;
                }

                std::string key = line.substr(0, separator);
                std::string value = line.substr(separator + 1);

                try {
                    if (key == "name") {
                        item.name = value;
                    }
                    else if (key == "maxHp") {
                        item.maxHpBonus = std::stoi(value);
                    }
                    else if (key == "hpRegen") {
                        item.hpRegenBonus = std::stoi(value);
                    }
                    else if (key == "damage") {
                        item.damageBonus = std::stoi(value);
                    }
                    else if (key == "armor") {
                        item.armorBonus = std::stoi(value);
                    }
                    else if (key == "actionPoints") {
                        item.actionPointsBonus = std::stoi(value);
                    }
                    else if (key == "escapeChance") {
                        item.escapeChanceBonus = std::stoi(value);
                    }
                    else if (key == "steps") {
                        item.stepsBonus = std::stoi(value);
                    }
                    else if (key == "ability") {
                        item.ability = value;
                    }
                    else if (key == "abilityAP") {
                        item.abilityActionPoints = std::stoi(value);
                    }
                }
                catch (...) {
                    return false;
                }
            }

            return !item.name.empty();
        }

        std::vector<ItemTemplate> loadItemTemplates() {
            std::vector<ItemTemplate> templates;
            std::filesystem::path itemsDirectory = findItemsDirectory();
            if (itemsDirectory.empty()) {
                return templates;
            }

            std::error_code error;
            for (const std::filesystem::directory_entry& categoryDir :
                 std::filesystem::directory_iterator(itemsDirectory, error)) {
                if (error) {
                    break;
                }
                if (!categoryDir.is_directory()) {
                    continue;
                }

                std::string folderName = categoryDir.path().filename().string();
                for (const std::filesystem::directory_entry& itemFile :
                     std::filesystem::directory_iterator(categoryDir.path(), error)) {
                    if (error) {
                        break;
                    }
                    if (!itemFile.is_regular_file() || itemFile.path().extension() != ".txt") {
                        continue;
                    }

                    ItemTemplate item;
                    if (parseItemFile(itemFile.path(), folderName, item)) {
                        templates.push_back(std::move(item));
                    }
                }
            }

            return templates;
        }

        const std::vector<ItemTemplate>& itemTemplates() {
            static const std::vector<ItemTemplate> templates = loadItemTemplates();
            return templates;
        }

        void applyBonuses(Equipment& equipment, const ItemTemplate& item) {
            equipment.setMaxHpBonus(item.maxHpBonus);
            equipment.setHpRegenBonus(item.hpRegenBonus);
            equipment.setDamageBonus(item.damageBonus);
            equipment.setArmorBonus(item.armorBonus);
            equipment.setActionPointsBonus(item.actionPointsBonus);
            equipment.setEscapeChanceBonus(item.escapeChanceBonus);
            equipment.setStepsBonus(item.stepsBonus);
        }

        std::function<void(Character&, Character&)> createAbility(const std::string& abilityId) {
            if (abilityId == "bomb") {
                return [](Character&, Character& target) {
                    target.setHp(target.getHp() - 5.0f);
                };
            }

            if (abilityId == "dragonSlayer") {
                return [](Character&, Character& target) {
                    target.setHp(target.getHp() - 10.0f);
                };
            }

            if (abilityId == "devouringArmor") {
                return [](Character& owner, Character& target) {
                    owner.setHp(owner.getHp() - 10.0f);
                    target.setHp(target.getHp() - 15.0f);
                };
            }

            return {};
        }

        std::unique_ptr<Item> createItem(const ItemTemplate& item) {
            switch (item.kind) {
            case ItemKind::Artifact: {
                auto result = std::make_unique<Artifact>(item.name);
                applyBonuses(*result, item);
                result->setAbility(createAbility(item.ability), item.abilityActionPoints);
                return result;
            }
            case ItemKind::Weapon: {
                auto result = std::make_unique<Weapon>(item.name);
                applyBonuses(*result, item);
                result->setAbility(createAbility(item.ability), item.abilityActionPoints);
                return result;
            }
            case ItemKind::Armor: {
                auto result = std::make_unique<Armor>(item.name);
                applyBonuses(*result, item);
                result->setAbility(createAbility(item.ability), item.abilityActionPoints);
                return result;
            }
            case ItemKind::Treasure:
                return std::make_unique<Treasure>(item.name);
            default:
                return std::make_unique<Trinket>(item.name);
            }
        }

        const char* kindName(ItemKind kind) {
            switch (kind) {
            case ItemKind::Artifact: return "Artifact";
            case ItemKind::Weapon: return "Weapon";
            case ItemKind::Armor: return "Armor";
            case ItemKind::Trinket: return "Trinket";
            case ItemKind::Treasure: return "Treasure";
            default: return "Item";
            }
        }

        std::unique_ptr<Item> createRandomItem() {
            const std::vector<ItemTemplate>& templates = itemTemplates();
            if (templates.empty()) {
                return std::make_unique<Treasure>("Gold");
            }

            std::uniform_int_distribution<std::size_t> distribution(0, templates.size() - 1);
            return createItem(templates[distribution(randomGenerator())]);
        }

        int randomItemCount() {
            std::uniform_int_distribution<int> distribution(0, 99);
            int roll = distribution(randomGenerator());

            if (roll < 60) {
                return 1;
            }
            if (roll < 90) {
                return 2;
            }
            return 3;
        }

    }

    void fillWithRandomItems(Inventory& inventory) {
        int count = randomItemCount();

        for (int i = 0; i < count; ++i) {
            inventory.addItem(createRandomItem());
        }
    }

    std::unique_ptr<Item> createItemByTypeName(const std::string& typeName, const std::string& itemName) {
        for (const ItemTemplate& item : itemTemplates()) {
            if (typeName == kindName(item.kind) && itemName == item.name) {
                return createItem(item);
            }
        }

        if (typeName == "Weapon") return std::make_unique<Weapon>(itemName);
        if (typeName == "Armor") return std::make_unique<Armor>(itemName);
        if (typeName == "Artifact") return std::make_unique<Artifact>(itemName);
        if (typeName == "Trinket") return std::make_unique<Trinket>(itemName);
        if (typeName == "Treasure") return std::make_unique<Treasure>(itemName);
        return nullptr;
    }

}
