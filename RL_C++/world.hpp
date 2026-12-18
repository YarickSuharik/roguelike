#pragma once
#include "position.hpp"
#include "cell_content.hpp"
#include "character.hpp"
#include "map_state.hpp"
#include <memory>
#include <optional>
#include <string>
#include <type_traits>
#include <vector>

namespace rl {

    class Actor;
    class Camera;
    class PlayerCharacter;
    class Room;

    // даёт weak_from_this(): актёры получают слабую ссылку на мир, не становясь его владельцами
    class World : public std::enable_shared_from_this<World> {
    private:
        std::vector<std::shared_ptr<Actor>> m_actors;
        std::vector<std::shared_ptr<Character>> m_characters;
        std::vector<std::string> m_tileMap;
        int m_mapWidth;
        int m_mapHeight;
        std::shared_ptr<Camera> m_camera;
        std::weak_ptr<PlayerCharacter> m_playerCharacter;
        bool m_extracted = false;
        std::string m_currentMapFileName;
        std::string m_savedMainMapFileName;
        Position m_returnPortalPosition;
        std::shared_ptr<MapState> m_savedMainState;
        Room* m_currentRoom = nullptr;
        bool m_inRoom = false;
        bool m_mapChanged = false;
        Room* m_pendingRoom = nullptr;
        Position m_pendingRoomDirection;
        bool m_pendingRoomExit = false;
        Position m_pendingRoomExitDirection;

        void clearWorldData();
        std::shared_ptr<Actor> getActorAt(Position pos) const;
        void removeDeadActors();
        void processPendingRoomTransition();
        void enterRoom(Room& room, Position direction);
        void exitRoom(Position direction);
        std::shared_ptr<MapState> captureStateWithoutPlayer() const;
        void applyState(const MapState& state);
        void attachPlayer(const std::shared_ptr<PlayerCharacter>& player, Position position);
        void precreateRoomStates();

    public:
        World();
        ~World();

        bool initializeMap(const std::string& mapFileName, bool asRoom = false, bool spawnPlayer = true);
        std::optional<Position> findNearestFreePosition(Position startPos) const;
        std::vector<Position> findPath(Position from, Position to) const;
        std::weak_ptr<PlayerCharacter> getPlayerCharacter() const;
        const std::vector<std::shared_ptr<Actor>>& getActors() const;
        const std::vector<std::shared_ptr<Character>>& getCharacters() const;
        void runGame();
        void refreshCamera();
        void requestExtract();
        bool wasExtracted() const;
        void queueRoomEntry(Room& room, Position direction);
        void queueRoomExit(Position direction);

        template <typename T>
        std::weak_ptr<T> spawnActor(const std::string& name, Position startPos, const std::string& symbol) {
            std::optional<Position> freePosition = findNearestFreePosition(startPos);
            if (!freePosition) {
                return {};
            }

            auto actor = std::make_shared<T>(name, *freePosition, weak_from_this(), symbol);
            m_actors.push_back(actor);
            if constexpr (std::is_base_of_v<Character, T>) {
                m_characters.push_back(actor);
            }
            actor->onSpawned();
            return actor;
        }

        CellContent getObjectOnPos(Position pos) const;
        bool canMoveTo(Actor* movingActor, Position targetPos);

        std::string getTileAt(Position pos) const;
    };

}
