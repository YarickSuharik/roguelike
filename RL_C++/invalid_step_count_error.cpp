#include "invalid_step_count_error.hpp"

namespace rl {

    InvalidStepCountError::InvalidStepCountError(const std::string& message)
        : std::logic_error(message) {}

    InvalidStepCountError::~InvalidStepCountError() noexcept = default;

}