#pragma once
#include <memory>
#include <string>

namespace rl {

    class Item;
    class Inventory;

    void fillWithRandomItems(Inventory& inventory);
    std::unique_ptr<Item> createItemByTypeName(const std::string& typeName, const std::string& itemName);

}
