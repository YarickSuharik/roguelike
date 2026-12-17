#pragma once
#include "character.hpp"
#include <compare>
#include <functional>
#include <iosfwd>
#include <memory>
#include <string>

namespace rl {

    class Skeleton : public Character {
    private:
        static int s_createdCount;

        std::shared_ptr<std::string> m_loot;
        int m_inventoryNumber;
        std::function<std::string(const Skeleton&)> m_behavior;

    public:
        Skeleton();
        Skeleton(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol);
        Skeleton(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol, std::string loot);
        Skeleton(const Skeleton& other);
        Skeleton(Skeleton&& other) noexcept;
        Skeleton& operator=(const Skeleton& other);
        Skeleton& operator=(Skeleton&& other) noexcept;
        virtual ~Skeleton() noexcept;

        virtual void onSpawned() override;

        static int getCreatedCount();
        int getInventoryNumber() const;

        std::string getLoot() const;
        std::string getFirstLoot() const;
        bool hasLoot(const std::string& item) const;
        bool lootEquals(const std::string& expected) const;
        void addLoot(const std::string& item);
        void takeLootFrom(const Skeleton& source);
        void shareLootWith(Skeleton& other) const;

        void setBehavior(std::function<std::string(const Skeleton&)> behavior);
        std::string act() const;

        bool operator==(const Skeleton& other) const;
        std::strong_ordering operator<=>(const Skeleton& other) const;

        virtual std::unique_ptr<Character> clone() const override;

        friend std::ostream& operator<<(std::ostream& out, const Skeleton& skeleton);
    };

    std::ostream& operator<<(std::ostream& out, const Skeleton& skeleton);

}