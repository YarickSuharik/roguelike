#pragma once
#include "actor.hpp"
#include <string>

namespace rl {

    class Room : public Actor {
    private:
        std::string m_roomFileName;
        bool m_returnRoom = false;

    public:
        Room(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol);

        static std::string randomRoomFileName();

        void setRoomFileName(const std::string& fileName);
        const std::string& getRoomFileName() const;
        void setReturnRoom(bool returnRoom);
        bool isReturnRoom() const;

        bool onCollisionEvent(Actor* other) override;
    };

}
