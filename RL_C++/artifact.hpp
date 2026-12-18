#pragma once
#include "equipment.hpp"

namespace rl {

    class Artifact : public Equipment {
    public:
        explicit Artifact(std::string name);

        std::string getTypeName() const override;
    };

}
