#include "loot_transfer_error.hpp"

namespace rl {

    LootTransferError::LootTransferError(const std::string& message)
        : std::runtime_error(message) {}

    LootTransferError::~LootTransferError() noexcept = default;

}