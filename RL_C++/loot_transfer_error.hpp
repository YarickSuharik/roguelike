#pragma once
#include <stdexcept>
#include <string>

namespace rl {

    class LootTransferError : public std::runtime_error {
    public:
        explicit LootTransferError(const std::string& message);
        virtual ~LootTransferError() noexcept;
    };

}