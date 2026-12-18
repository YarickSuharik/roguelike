#pragma once
#include "equipment.hpp"

namespace rl {

    class Weapon : public Equipment {
    public:
        explicit Weapon(std::string name);

        std::string getTypeName() const override;
    };

}
