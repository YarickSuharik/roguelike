#include "room.hpp"
#include "player_character.hpp"
#include "world.hpp"
#include <array>
#include <random>
#include <utility>

namespace rl {

    Room::Room(std::string name, Position startPos, const std::weak_ptr<World>& worldContext, std::string symbol)
        : Actor(std::move(name), startPos, worldContext, std::move(symbol)) {}

    std::string Room::randomRoomFileName() {
        static const std::array<std::string, 3> ROOM_FILES = {
            "[R]-Room1.txt",
            "[R]-Room2.txt",
            "[R]-TreasureRoom.txt"
        };
        static std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<std::size_t> distribution(0, ROOM_FILES.size() - 1);
        return ROOM_FILES[distribution(generator)];
    }

    void Room::setRoomFileName(const std::string& fileName) {
        m_roomFileName = fileName;
    }

    const std::string& Room::getRoomFileName() const {
        return m_roomFileName;
    }

    void Room::setReturnRoom(bool returnRoom) {
        m_returnRoom = returnRoom;
    }

    bool Room::isReturnRoom() const {
        return m_returnRoom;
    }

    void Room::setRoomState(std::shared_ptr<MapState> roomState) {
        m_roomState = std::move(roomState);
    }

    std::shared_ptr<MapState> Room::getRoomState() const {
        return m_roomState;
    }

    bool Room::onCollisionEvent(Actor* other) {
        PlayerCharacter* player = dynamic_cast<PlayerCharacter*>(other);
        if (!player) {
            return true;
        }

        auto world = player->getWorldContext().lock();
        if (!world) {
            return true;
        }

        Position from = player->getActorLocation();
        Position to = getActorLocation();
        int dx = (to.x > from.x) - (to.x < from.x);
        int dy = (to.y > from.y) - (to.y < from.y);

        if (m_returnRoom) {
            world->queueRoomExit(Position(dx, dy));
        }
        else {
            world->queueRoomEntry(*this, Position(dx, dy));
        }

        return false;
    }

}
