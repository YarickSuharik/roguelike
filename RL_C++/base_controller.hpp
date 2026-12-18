#pragma once
#include <memory>

namespace rl {

    class Character;

    class BaseController {
    protected:
        std::weak_ptr<Character> m_possessedCharacter;

    public:
        BaseController();
        virtual ~BaseController() noexcept;

        virtual void possess(const std::weak_ptr<Character>& character);
        virtual bool wouldMove() const;

        void update();
        virtual void makeStep() = 0;
    };

}
