#pragma once
#include <stdexcept>
#include <string>

namespace rl {

    class InvalidStepCountError : public std::logic_error {
    public:
        explicit InvalidStepCountError(const std::string& message);
        virtual ~InvalidStepCountError() noexcept;
    };

}