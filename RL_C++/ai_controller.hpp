#pragma once
#include "base_controller.hpp"
#include "i_configurable.hpp"
#include "i_move_behavior.hpp"
#include <memory>
#include <string>

namespace rl {

    class AIController : public BaseController, public IConfigurable {
    private:
        std::unique_ptr<IMoveBehavior> m_behavior;

    public:
        AIController();
        virtual ~AIController() noexcept;

        virtual void makeStep() override;
        virtual std::unique_ptr<BaseController> clone() const override;
        virtual std::string describe() const override;

        // скрывает не виртуальный BaseController::getTypeName()
        std::string getTypeName() const;

        virtual void setMoveBehavior(std::unique_ptr<IMoveBehavior> behavior) override;
        virtual std::string getBehaviorName() const override;
    };

}