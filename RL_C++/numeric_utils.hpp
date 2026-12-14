#pragma once
#include <concepts>
#include <vector>

namespace rl {

    template <typename T>
    concept Numeric = std::integral<T> || std::floating_point<T>;

    template <Numeric T>
    T sumValues(const std::vector<T>& values) {
        T result{};

        for (const T& value : values) {
            result += value;
        }

        return result;
    }

    // Пример недопустимого вызова (не компилируется из-за ограничения концептом):
    // sumValues(std::vector<std::string>{"a", "b"});

}