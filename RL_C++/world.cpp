#include "world.hpp"
#include "actor.hpp"
#include "base_controller.hpp"
#include "camera.hpp"
#include "chest.hpp"
#include "enemy.hpp"
#include "enemy_factory.hpp"
#include "extraction.hpp"
#include "player_character.hpp"
#include "room.hpp"
#include "skeleton.hpp"
#include <algorithm>
#include <chrono>
#include <deque>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <system_error>
#include <thread>
#include <utility>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

namespace rl {

    namespace {

        std::filesystem::path executableDirectory() {
            wchar_t buffer[32768];
            DWORD length = GetModuleFileNameW(nullptr, buffer, static_cast<DWORD>(std::size(buffer)));
            if (length == 0 || length == std::size(buffer)) {
                return {};
            }
            return std::filesystem::path(buffer).parent_path();
        }

        std::filesystem::path findMapFile(const std::string& mapFileName) {
            const std::filesystem::path relativePath =
                std::filesystem::path("RL_Data") / "maps" / mapFileName;
            std::vector<std::filesystem::path> starts;

            std::filesystem::path exeDir = executableDirectory();
            if (!exeDir.empty()) {
                starts.push_back(exeDir);
            }

            std::error_code error;
            std::filesystem::path current = std::filesystem::current_path(error);
            if (!error) {
                starts.push_back(current);
            }

            for (const std::filesystem::path& start : starts) {
                std::filesystem::path directory = start;
                for (int depth = 0; depth < 6 && !directory.empty(); ++depth) {
                    std::filesystem::path candidate = directory / relativePath;
                    if (std::filesystem::exists(candidate, error) && !error) {
                        return candidate;
                    }
                    error.clear();
                    std::filesystem::path parent = directory.parent_path();
                    if (parent == directory) {
                        break;
                    }
                    directory = parent;
                }
            }

            return {};
        }

    }

    World::World()
        : m_mapWidth(0), m_mapHeight(0),
          m_camera(std::make_shared<Camera>(Position(0, 0), 81, 21)) {}

    World::~World() {
        clearWorldData();
    }

    void World::clearWorldData() {
        m_tileMap.clear();
        m_actors.clear();
        m_characters.clear();
        m_mapWidth = 0;
        m_mapHeight = 0;
        m_playerCharacter.reset();
        m_extracted = false;
        m_currentMapFileName.clear();
        m_savedMainMapFileName.clear();
        m_returnPortalPosition = Position();
        m_savedMainState.reset();
        m_currentRoom = nullptr;
        m_inRoom = false;
        m_mapChanged = false;
        m_pendingRoom = nullptr;
        m_pendingRoomDirection = Position();
        m_pendingRoomExit = false;
        m_pendingRoomExitDirection = Position();
        if (m_camera) {
            m_camera->setTrackedActor({});
        }
    }

    bool World::initializeMap(const std::string& mapFileName, bool asRoom, bool spawnPlayer) {
        clearWorldData();

        std::filesystem::path fullPath = findMapFile(mapFileName);
        if (fullPath.empty()) {
            std::cout << "[World Error] Failed to find map file: " << mapFileName << "\n";
            clearWorldData();
            return false;
        }

        std::ifstream file(fullPath);

        if (!file.is_open()) {
            std::cout << "[World Error] Failed to open map file: " << fullPath.string() << "\n";
            clearWorldData();
            return false;
        }

        std::vector<std::vector<std::string>> parsedLines;
        std::string line;
        int maxWidth = 0;

        while (std::getline(file, line)) {
            std::vector<std::string> currentParsedLine;
            for (size_t i = 0; i < line.length();) {
                std::string symbol = "";
                unsigned char c = line[i];
                if (c < 0x80) {
                    symbol += line[i];
                    i += 1;
                }
                else if ((c & 0xE0) == 0xC0) {
                    symbol += line.substr(i, 2);
                    i += 2;
                }
                else if ((c & 0xF0) == 0xE0) {
                    symbol += line.substr(i, 3);
                    i += 3;
                }
                else if ((c & 0xF8) == 0xF0) {
                    symbol += line.substr(i, 4);
                    i += 4;
                }
                else {
                    symbol += line[i];
                    i += 1;
                }
                currentParsedLine.push_back(symbol);
            }
            parsedLines.push_back(currentParsedLine);
            if (static_cast<int>(currentParsedLine.size()) > maxWidth) {
                maxWidth = static_cast<int>(currentParsedLine.size());
            }
        }
        file.close();

        if (parsedLines.empty()) {
            clearWorldData();
            return false;
        }

        m_mapHeight = static_cast<int>(parsedLines.size());
        m_mapWidth = maxWidth;
        m_tileMap.assign(
            static_cast<std::size_t>(m_mapWidth) * static_cast<std::size_t>(m_mapHeight),
            " "
        );
        std::vector<Position> playerSpawns;
        std::vector<std::pair<Position, char>> enemySpawns;
        std::vector<Position> chestSpawns;
        std::vector<Position> extractionSpawns;
        std::vector<Position> roomSpawns;

        for (int y = 0; y < m_mapHeight; ++y) {
            const auto& currentLine = parsedLines[y];
            for (int x = 0; x < m_mapWidth; ++x) {
                std::string symbol = " ";

                if (x < static_cast<int>(currentLine.size())) {
                    symbol = currentLine[x];
                }

                if (symbol == "@") {
                    playerSpawns.emplace_back(x, y);
                    m_tileMap[y * m_mapWidth + x] = " ";
                }
                else if (symbol == "E" ||
                         (symbol.size() == 1 && findEnemyTemplate(symbol[0]) != nullptr)) {
                    enemySpawns.emplace_back(Position(x, y), symbol[0]);
                    m_tileMap[y * m_mapWidth + x] = " ";
                }
                else if (symbol == "C") {
                    chestSpawns.emplace_back(x, y);
                    m_tileMap[y * m_mapWidth + x] = " ";
                }
                else if (symbol == "X") {
                    extractionSpawns.emplace_back(x, y);
                    m_tileMap[y * m_mapWidth + x] = " ";
                }
                else if (symbol == "R") {
                    roomSpawns.emplace_back(x, y);
                    m_tileMap[y * m_mapWidth + x] = " ";
                }
                else {
                    m_tileMap[y * m_mapWidth + x] = symbol;
                }
            }
        }

        if (spawnPlayer) {
            for (const Position& position : playerSpawns) {
                auto player = spawnActor<PlayerCharacter>("Player", position, "@");
                if (!player.expired()) {
                    m_playerCharacter = player;
                }
            }
        }

        for (const auto& [position, marker] : enemySpawns) {
            const EnemyTemplate* enemyData = marker == 'E'
                ? &randomEnemyTemplate()
                : findEnemyTemplate(marker);

            if (!enemyData) {
                continue;
            }

            auto enemy = spawnActor<Enemy>(
                enemyData->name,
                position,
                std::string(1, enemyData->symbol)
            );

            if (auto spawned = enemy.lock()) {
                spawned->setMaxHp(enemyData->maxHp);
                spawned->setHp(static_cast<float>(enemyData->maxHp));
                spawned->setHpRegen(enemyData->hpRegen);
                spawned->setDamage(enemyData->damage);
                spawned->setArmor(enemyData->armor);
                spawned->setAggressionRadius(enemyData->aggressionRadius);
                spawned->setSteps(enemyData->steps);
                spawned->initializeRandomItems();
            }
        }

        for (const Position& position : chestSpawns) {
            spawnActor<Chest>("Chest", position, "C");
        }

        for (const Position& position : extractionSpawns) {
            spawnActor<Extraction>("Extraction", position, "X");
        }

        for (const Position& position : roomSpawns) {
            auto room = spawnActor<Room>("Room", position, "R");
            if (auto spawnedRoom = room.lock()) {
                if (asRoom) {
                    spawnedRoom->setReturnRoom(true);
                }
                else {
                    spawnedRoom->setRoomFileName(Room::randomRoomFileName());
                }
            }
        }

        m_currentMapFileName = mapFileName;
        m_inRoom = asRoom;

        if (!asRoom && spawnPlayer) {
            precreateRoomStates();
        }

        if (m_camera) {
            m_camera->setTrackedActor(m_playerCharacter);
            m_camera->refresh(*this);
        }

        return true;
    }

    std::weak_ptr<PlayerCharacter> World::getPlayerCharacter() const {
        return m_playerCharacter;
    }

    const std::vector<std::shared_ptr<Actor>>& World::getActors() const {
        return m_actors;
    }

    const std::vector<std::shared_ptr<Character>>& World::getCharacters() const {
        return m_characters;
    }

    void World::runGame() {
        while (true) {
            auto player = m_playerCharacter.lock();
            if (!player || player->isDead()) {
                break;
            }

            std::vector<std::shared_ptr<Character>> turnCharacters = m_characters;
            bool mapChanged = false;

            for (const auto& character : turnCharacters) {
                Enemy* enemy = dynamic_cast<Enemy*>(character.get());
                bool isEnemy = enemy != nullptr;

                for (int step = 0; step < character->getSteps(); ++step) {
                    if (character->isDead()) {
                        break;
                    }

                    auto controller = character->getController();
                    if (!controller) {
                        break;
                    }

                    bool visible = isEnemy && m_camera && m_camera->isVisible(character->getActorLocation());

                    if (visible && controller->wouldMove()) {
                        std::this_thread::sleep_for(std::chrono::milliseconds(100));
                    }

                    controller->update();
                    removeDeadActors();
                    processPendingRoomTransition();

                    if (m_mapChanged) {
                        m_mapChanged = false;
                        mapChanged = true;
                        break;
                    }

                    if (m_extracted) {
                        return;
                    }

                    if (auto currentPlayer = m_playerCharacter.lock(); !currentPlayer || currentPlayer->isDead()) {
                        return;
                    }

                    if (m_camera && (!isEnemy || visible)) {
                        m_camera->refresh(*this);
                    }
                }

                if (mapChanged) {
                    break;
                }
            }

            if (mapChanged) {
                continue;
            }

            for (const auto& character : m_characters) {
                character->dealHeal();
            }
        }
    }

    void World::refreshCamera() {
        if (m_camera) {
            m_camera->refresh(*this);
        }
    }

    void World::requestExtract() {
        m_extracted = true;
    }

    bool World::wasExtracted() const {
        return m_extracted;
    }

    void World::queueRoomEntry(Room& room, Position direction) {
        m_pendingRoom = &room;
        m_pendingRoomDirection = direction;
    }

    void World::queueRoomExit(Position direction) {
        m_pendingRoomExit = true;
        m_pendingRoomExitDirection = direction;
    }

    void World::processPendingRoomTransition() {
        if (m_pendingRoomExit) {
            m_pendingRoomExit = false;
            exitRoom(m_pendingRoomExitDirection);
            return;
        }

        if (m_pendingRoom) {
            Room* room = m_pendingRoom;
            m_pendingRoom = nullptr;
            enterRoom(*room, m_pendingRoomDirection);
        }
    }

    std::shared_ptr<MapState> World::captureStateWithoutPlayer() const {
        auto state = std::make_shared<MapState>();
        state->tileMap = m_tileMap;
        state->width = m_mapWidth;
        state->height = m_mapHeight;

        auto player = m_playerCharacter.lock();
        for (const auto& actor : m_actors) {
            if (actor.get() != player.get()) {
                state->actors.push_back(actor);
            }
        }
        for (const auto& character : m_characters) {
            if (character.get() != player.get()) {
                state->characters.push_back(character);
            }
        }

        return state;
    }

    void World::applyState(const MapState& state) {
        m_tileMap = state.tileMap;
        m_mapWidth = state.width;
        m_mapHeight = state.height;
        m_actors = state.actors;
        m_characters = state.characters;
        m_playerCharacter.reset();
        m_extracted = false;
        if (m_camera) {
            m_camera->setTrackedActor({});
        }
    }

    void World::attachPlayer(const std::shared_ptr<PlayerCharacter>& player, Position position) {
        if (!player) {
            return;
        }

        if (!player->setActorLocation(position)) {
            if (auto freePosition = findNearestFreePosition(position)) {
                player->setActorLocation(*freePosition);
            }
        }

        m_playerCharacter = player;
        m_actors.push_back(player);
        m_characters.push_back(player);

        if (m_camera) {
            m_camera->setTrackedActor(player);
            m_camera->refresh(*this);
        }
    }

    void World::precreateRoomStates() {
        auto player = m_playerCharacter.lock();
        if (!player) {
            return;
        }

        auto mainState = captureStateWithoutPlayer();
        std::string mainMapFile = m_currentMapFileName;
        std::vector<std::shared_ptr<Room>> rooms;

        for (const auto& actor : m_actors) {
            auto room = std::dynamic_pointer_cast<Room>(actor);
            if (room && !room->isReturnRoom()) {
                rooms.push_back(room);
            }
        }

        for (const auto& room : rooms) {
            if (room->getRoomState()) {
                continue;
            }

            std::string roomFile = room->getRoomFileName();
            if (roomFile.empty()) {
                roomFile = Room::randomRoomFileName();
                room->setRoomFileName(roomFile);
            }

            if (!initializeMap(roomFile, true, false)) {
                applyState(*mainState);
                attachPlayer(player, player->getActorLocation());
                m_currentMapFileName = mainMapFile;
                m_inRoom = false;
                continue;
            }

            room->setRoomState(captureStateWithoutPlayer());

            applyState(*mainState);
            attachPlayer(player, player->getActorLocation());
            m_currentMapFileName = mainMapFile;
            m_inRoom = false;
        }
    }

    void World::enterRoom(Room& room, Position direction) {
        auto player = m_playerCharacter.lock();
        if (!player) {
            return;
        }

        std::shared_ptr<MapState> roomState = room.getRoomState();
        if (!roomState) {
            return;
        }

        m_savedMainState = captureStateWithoutPlayer();
        m_savedMainMapFileName = m_currentMapFileName;
        m_returnPortalPosition = room.getActorLocation();

        applyState(*roomState);
        m_currentRoom = &room;
        m_inRoom = true;
        m_currentMapFileName = room.getRoomFileName();

        Position roomRPosition(
            m_mapWidth / 2,
            m_mapHeight / 2
        );
        for (const auto& actor : m_actors) {
            if (Room* roomActor = dynamic_cast<Room*>(actor.get()); roomActor && roomActor->isReturnRoom()) {
                roomRPosition = roomActor->getActorLocation();
                break;
            }
        }

        Position spawnPosition(roomRPosition.x + direction.x, roomRPosition.y + direction.y);
        attachPlayer(player, spawnPosition);

        m_mapChanged = true;
    }

    void World::exitRoom(Position direction) {
        auto player = m_playerCharacter.lock();
        if (!player || !m_currentRoom || !m_savedMainState) {
            return;
        }

        m_currentRoom->setRoomState(captureStateWithoutPlayer());

        Position returnPosition(
            m_returnPortalPosition.x + direction.x,
            m_returnPortalPosition.y + direction.y
        );
        std::string mainMapFile = m_savedMainMapFileName;

        applyState(*m_savedMainState);
        m_savedMainState.reset();
        m_currentRoom = nullptr;
        m_savedMainMapFileName.clear();
        m_returnPortalPosition = Position();
        m_inRoom = false;
        m_currentMapFileName = mainMapFile;

        attachPlayer(player, returnPosition);

        m_mapChanged = true;
    }

    void World::removeDeadActors() {
        m_characters.erase(
            std::remove_if(m_characters.begin(), m_characters.end(),
                [](const std::shared_ptr<Character>& character) {
                    Enemy* enemy = dynamic_cast<Enemy*>(character.get());
                    return enemy && enemy->isDead();
                }),
            m_characters.end()
        );

        m_actors.erase(
            std::remove_if(m_actors.begin(), m_actors.end(),
                [](const std::shared_ptr<Actor>& actor) {
                    Enemy* enemy = dynamic_cast<Enemy*>(actor.get());
                    if (enemy) {
                        return enemy->isDead();
                    }

                    Chest* chest = dynamic_cast<Chest*>(actor.get());
                    return chest && chest->isDestroyed();
                }),
            m_actors.end()
        );
    }

    std::optional<Position> World::findNearestFreePosition(Position startPos) const {
        if (m_mapWidth <= 0 || m_mapHeight <= 0) {
            return std::nullopt;
        }

        Position start(
            std::clamp(startPos.x, 0, m_mapWidth - 1),
            std::clamp(startPos.y, 0, m_mapHeight - 1)
        );

        auto isFree = [this](Position pos) {
            CellContent content = getObjectOnPos(pos);
            return !content.isWall && content.actorPtr.expired();
        };

        if (isFree(start)) {
            return start;
        }

        std::vector<std::vector<bool>> visited(
            static_cast<std::size_t>(m_mapHeight),
            std::vector<bool>(static_cast<std::size_t>(m_mapWidth), false)
        );
        std::deque<Position> queue;
        queue.push_back(start);
        visited[static_cast<std::size_t>(start.y)][static_cast<std::size_t>(start.x)] = true;

        static const Position DIRECTION_OFFSETS[] = {
            Position(0, -1), Position(1, -1), Position(1, 0), Position(1, 1),
            Position(0, 1), Position(-1, 1), Position(-1, 0), Position(-1, -1)
        };

        while (!queue.empty()) {
            Position current = queue.front();
            queue.pop_front();

            for (const Position& offset : DIRECTION_OFFSETS) {
                Position next(current.x + offset.x, current.y + offset.y);

                if (next.x < 0 || next.x >= m_mapWidth || next.y < 0 || next.y >= m_mapHeight) {
                    continue;
                }

                if (visited[static_cast<std::size_t>(next.y)][static_cast<std::size_t>(next.x)]) {
                    continue;
                }

                if (isFree(next)) {
                    return next;
                }

                visited[static_cast<std::size_t>(next.y)][static_cast<std::size_t>(next.x)] = true;
                queue.push_back(next);
            }
        }

        return std::nullopt;
    }

    std::vector<Position> World::findPath(Position from, Position to) const {
        if (m_mapWidth <= 0 || m_mapHeight <= 0 || m_tileMap.empty()) {
            return {};
        }

        auto inBounds = [this](Position pos) {
            return pos.x >= 0 && pos.x < m_mapWidth && pos.y >= 0 && pos.y < m_mapHeight;
        };

        if (!inBounds(from) || !inBounds(to)) {
            return {};
        }

        auto indexOf = [this](Position pos) {
            return pos.y * m_mapWidth + pos.x;
        };

        auto isWall = [this, &indexOf](Position pos) {
            return m_tileMap[static_cast<std::size_t>(indexOf(pos))] != " ";
        };

        if (isWall(from) || isWall(to)) {
            return {};
        }

        const int totalCells = m_mapWidth * m_mapHeight;
        std::vector<int> parent(static_cast<std::size_t>(totalCells), -1);
        std::vector<char> visited(static_cast<std::size_t>(totalCells), 0);
        std::deque<int> queue;

        int startIndex = indexOf(from);
        int goalIndex = indexOf(to);
        parent[static_cast<std::size_t>(startIndex)] = startIndex;
        visited[static_cast<std::size_t>(startIndex)] = 1;
        queue.push_back(startIndex);

        static const Position DIRECTION_OFFSETS[] = {
            Position(0, -1), Position(1, -1), Position(1, 0), Position(1, 1),
            Position(0, 1), Position(-1, 1), Position(-1, 0), Position(-1, -1)
        };

        while (!queue.empty()) {
            int currentIndex = queue.front();
            queue.pop_front();

            if (currentIndex == goalIndex) {
                break;
            }

            Position current(currentIndex % m_mapWidth, currentIndex / m_mapWidth);

            for (const Position& offset : DIRECTION_OFFSETS) {
                Position next(current.x + offset.x, current.y + offset.y);
                if (!inBounds(next)) {
                    continue;
                }

                int nextIndex = indexOf(next);
                if (visited[static_cast<std::size_t>(nextIndex)] || isWall(next)) {
                    continue;
                }

                if (offset.x != 0 && offset.y != 0) {
                    Position sideX(current.x + offset.x, current.y);
                    Position sideY(current.x, current.y + offset.y);
                    if (isWall(sideX) || isWall(sideY)) {
                        continue;
                    }
                }

                visited[static_cast<std::size_t>(nextIndex)] = 1;
                parent[static_cast<std::size_t>(nextIndex)] = currentIndex;
                queue.push_back(nextIndex);
            }
        }

        if (!visited[static_cast<std::size_t>(goalIndex)]) {
            return {};
        }

        std::vector<Position> path;
        int currentIndex = goalIndex;
        while (currentIndex != startIndex) {
            path.push_back(Position(currentIndex % m_mapWidth, currentIndex / m_mapWidth));
            currentIndex = parent[static_cast<std::size_t>(currentIndex)];
        }
        path.push_back(from);
        std::reverse(path.begin(), path.end());

        return path;
    }

    CellContent World::getObjectOnPos(Position pos) const {
        if (pos.x < 0 || pos.x >= m_mapWidth || pos.y < 0 || pos.y >= m_mapHeight) {
            return CellContent(true, {});
        }

        if (m_tileMap.empty()) {
            return CellContent(true, {});
        }

        if (m_tileMap[pos.y * m_mapWidth + pos.x] != " ") {
            return CellContent(true, {});
        }

        return CellContent(false, getActorAt(pos));
    }

    bool World::canMoveTo(Actor* movingActor, Position targetPos) {
        CellContent content = getObjectOnPos(targetPos);

        if (content.isWall) {
            return false;
        }

        if (auto occupant = content.actorPtr.lock()) {
            if (occupant.get() != movingActor && occupant->onCollisionEvent(movingActor)) {
                return false;
            }
        }

        return true;
    }

    std::shared_ptr<Actor> World::getActorAt(Position pos) const {
        auto it = std::find_if(m_actors.begin(), m_actors.end(),
            [pos](const std::shared_ptr<Actor>& actor) {
                if (!actor) return false;
                Position actorPos = actor->getActorLocation();
                return actorPos.x == pos.x && actorPos.y == pos.y;
            });
        return it != m_actors.end() ? *it : nullptr;
    }

    std::string World::getTileAt(Position pos) const {
        if (pos.x < 0 || pos.x >= m_mapWidth || pos.y < 0 || pos.y >= m_mapHeight || m_tileMap.empty()) {
            return " ";
        }
        return m_tileMap[pos.y * m_mapWidth + pos.x];
    }

}
