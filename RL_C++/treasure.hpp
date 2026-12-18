#pragma once
#include "item.hpp"

namespace rl {

    class Treasure : public Item {
    public:
        explicit Treasure(std::string name);

        std::string getTypeName() const override;
    };

}
