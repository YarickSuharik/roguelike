#pragma once
#include "base_controller.hpp"
#include "i_move_behavior.hpp"
#include <memory>

namespace rl {

    class AIController : public BaseController {
    private:
        std::unique_ptr<IMoveBehavior> m_behavior;

    public:
        AIController();
        virtual ~AIController() noexcept;

        virtual bool wouldMove() const override;
        virtual void makeStep() override;
    };

}
