#pragma once
#include <compare>

namespace rl {
    struct Position {
        int x;
        int y;
        Position() : x(0), y(0) {}
        Position(int startX, int startY) : x(startX), y(startY) {}

        bool operator==(const Position&) const = default;
        auto operator<=>(const Position&) const = default;

        Position operator+(const Position& other) const {
            return Position(x + other.x, y + other.y);
        }

        Position& operator+=(const Position& other) {
            x += other.x;
            y += other.y;
            return *this;
        }
    };
}