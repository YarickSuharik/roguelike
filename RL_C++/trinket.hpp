#pragma once
#include "item.hpp"

namespace rl {

    class Trinket : public Item {
    public:
        explicit Trinket(std::string name);

        std::string getTypeName() const override;
    };

}
