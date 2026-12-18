#pragma once
#include "base_controller.hpp"

namespace rl {

    class PlayerController final : public BaseController {
    public:
        virtual void makeStep() override;
    };

}
