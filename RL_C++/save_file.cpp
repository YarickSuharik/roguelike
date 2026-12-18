#include "save_file.hpp"
#include "character.hpp"
#include "inventory.hpp"
#include "item.hpp"
#include "item_factory.hpp"
#include <Windows.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

namespace rl {

    namespace {

        std::filesystem::path executableDirectory() {
            wchar_t buffer[32768];
            DWORD length = GetModuleFileNameW(nullptr, buffer, static_cast<DWORD>(std::size(buffer)));
            if (length == 0 || length == std::size(buffer)) {
                return {};
            }
            return std::filesystem::path(buffer).parent_path();
        }

        std::filesystem::path findSaveFile(bool createDirectory) {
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
                    std::filesystem::path candidateDirectory = directory / "RL_Data" / "saves";
                    if (std::filesystem::is_directory(candidateDirectory, error) && !error) {
                        return candidateDirectory / "save.txt";
                    }
                    error.clear();
                    std::filesystem::path parent = directory.parent_path();
                    if (parent == directory) {
                        break;
                    }
                    directory = parent;
                }
            }

            if (!createDirectory || starts.empty()) {
                return {};
            }

            std::filesystem::path savesDirectory = starts.front() / "RL_Data" / "saves";
            std::filesystem::create_directories(savesDirectory, error);
            if (error) {
                return {};
            }
            return savesDirectory / "save.txt";
        }

        bool createAndEquip(Character& character, const std::string& typeName, const std::string& itemName) {
            std::unique_ptr<Item> item = createItemByTypeName(typeName, itemName);
            if (!item) {
                return false;
            }

            Inventory& inventory = character.getInventory();
            inventory.addItem(std::move(item));
            return character.equipItem(inventory.getItems().size() - 1);
        }

    }

    void SaveFile::load(Character& character, bool loadStorage) {
        character.getInventory().clear();

        std::filesystem::path path = findSaveFile(false);
        if (path.empty()) {
            return;
        }

        std::ifstream file(path);
        if (!file.is_open()) {
            return;
        }

        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.empty() || line[0] == '#') {
                continue;
            }

            std::size_t separator = line.find('=');
            if (separator == std::string::npos) {
                continue;
            }

            std::string key = line.substr(0, separator);
            std::string value = line.substr(separator + 1);
            std::size_t typeSeparator = value.find('|');
            if (typeSeparator == std::string::npos) {
                continue;
            }

            std::string typeName = value.substr(0, typeSeparator);
            std::string itemName = value.substr(typeSeparator + 1);

            if (key == "storage") {
                if (!loadStorage) {
                    continue;
                }

                std::unique_ptr<Item> item = createItemByTypeName(typeName, itemName);
                if (item) {
                    character.getInventory().addItem(std::move(item));
                }
            }
            else if (key == "weapon" || key == "armor" || key == "artifact") {
                createAndEquip(character, typeName, itemName);
            }
        }
    }

    void SaveFile::save(
        const Character& character,
        const Inventory& storage,
        const Inventory* extraStorage,
        bool saveEquipment
    ) {
        std::filesystem::path path = findSaveFile(true);
        if (path.empty()) {
            return;
        }

        std::ofstream file(path);
        if (!file.is_open()) {
            return;
        }

        const Inventory& inventory = character.getInventory();

        auto writeItem = [&file](const char* key, const Item* item) {
            if (item) {
                file << key << "=" << item->getTypeName() << "|" << item->getName() << "\n";
            }
        };

        if (saveEquipment) {
            writeItem("weapon", inventory.getWeapon());
            writeItem("armor", inventory.getArmor());

            for (std::size_t i = 0; i < 4; ++i) {
                writeItem("artifact", inventory.getArtifact(i));
            }
        }

        for (const std::unique_ptr<Item>& item : storage.getItems()) {
            writeItem("storage", item.get());
        }

        if (extraStorage) {
            for (const std::unique_ptr<Item>& item : extraStorage->getItems()) {
                writeItem("storage", item.get());
            }
        }
    }

}
