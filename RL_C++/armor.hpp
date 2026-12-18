#pragma once
#include "equipment.hpp"

namespace rl {

    class Armor : public Equipment {
    public:
        explicit Armor(std::string name);

        std::string getTypeName() const override;
    };

}
