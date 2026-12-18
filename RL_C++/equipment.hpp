#pragma once
#include "item.hpp"

namespace rl {

    class Equipment : public Item {
    public:
        explicit Equipment(std::string name);
    };

}
