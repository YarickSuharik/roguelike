#pragma once
#include <iosfwd>
#include <memory>
#include <string>

namespace rl {

    class Character;

    class BaseController {
    protected:
        std::weak_ptr<Character> m_possessedCharacter;

    public:
        BaseController();
        virtual ~BaseController() noexcept;

        virtual void possess(const std::weak_ptr<Character>& character);

        void update();
        virtual void makeStep() = 0;
        virtual std::unique_ptr<BaseController> clone() const = 0;
        virtual std::string describe() const;

        // не виртуальный: вызывается по статическому типу, наследник его только скрывает
        std::string getTypeName() const;

        std::weak_ptr<Character> getPossessedCharacter() const;
    };

    std::ostream& operator<<(std::ostream& out, const BaseController& controller);

}