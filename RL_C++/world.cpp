#include "world.hpp"
#include "actor.hpp"
#include "camera.hpp"
#include "player_character.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <system_error>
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
          m_lootPrices{ {"bone", 1}, {"gold", 10}, {"gem", 50} } {}

    World::~World() {
        clearWorldData();
    }

    void World::clearWorldData() {
        m_tileMap.reset();
        m_actors.clear();
        m_mapWidth = 0;
        m_mapHeight = 0;
        m_cameraContext.reset();
        m_playerCharacter.reset();
    }

    void World::registerCamera(const std::weak_ptr<Camera>& camera) {
        m_cameraContext = camera;
    }

    void World::notifyCameraRefresh() const {
        if (auto camera = m_cameraContext.lock()) {
            camera->refresh();
        }
    }

    bool World::initializeMap(const std::string& mapFileName) {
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
        m_tileMap = std::make_unique<std::string[]>(m_mapWidth * m_mapHeight);

        for (int y = 0; y < m_mapHeight; ++y) {
            const auto& currentLine = parsedLines[y];
            for (int x = 0; x < m_mapWidth; ++x) {
                if (x < static_cast<int>(currentLine.size())) {
                    m_tileMap[y * m_mapWidth + x] = currentLine[x];
                }
                else {
                    m_tileMap[y * m_mapWidth + x] = " ";
                }
            }
        }

        return true;
    }

    CellContent World::getObjectOnPos(Position pos) const {
        if (pos.x < 0 || pos.x >= m_mapWidth || pos.y < 0 || pos.y >= m_mapHeight) {
            return CellContent(true, {});
        }

        if (!m_tileMap) {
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
            if (occupant.get() != movingActor && occupant->onCollisionEvent()) {
                return false;
            }
        }

        return true;
    }

    bool World::destroyActor(Actor* actor) {
        if (actor == nullptr) {
            return false;
        }

        auto it = std::find_if(m_actors.begin(), m_actors.end(),
            [actor](const std::shared_ptr<Actor>& entry) { return entry.get() == actor; });

        if (it == m_actors.end()) {
            return false;
        }

        m_actors.erase(it);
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
        if (pos.x < 0 || pos.x >= m_mapWidth || pos.y < 0 || pos.y >= m_mapHeight || !m_tileMap) {
            return " ";
        }
        return m_tileMap[pos.y * m_mapWidth + pos.x];
    }

    void World::logTurn(const std::string& event) {
        m_turnLog.push_back(event);
    }

    const std::list<std::string>& World::getTurnLog() const {
        return m_turnLog;
    }

    int World::getLootPrice(const std::string& item) const {
        auto it = m_lootPrices.find(item);
        return it != m_lootPrices.end() ? it->second : 0;
    }

    const std::map<std::string, int>& World::getLootPrices() const {
        return m_lootPrices;
    }

    std::vector<std::string> World::describeActors() const {
        std::vector<std::string> descriptions;
        descriptions.reserve(m_actors.size());

        std::transform(m_actors.begin(), m_actors.end(), std::back_inserter(descriptions),
            [this](const std::shared_ptr<Actor>& actor) {
                Position pos = actor->getActorLocation();
                return actor->getActorName() + " at (" + std::to_string(pos.x) + ", " +
                       std::to_string(pos.y) + ") tile=" + getTileAt(pos);
            });

        return descriptions;
    }

    int World::getWidth() const { return m_mapWidth; }
    int World::getHeight() const { return m_mapHeight; }

    void World::setPlayerCharacter(const std::weak_ptr<PlayerCharacter>& player) {
        m_playerCharacter = player;
    }

    std::shared_ptr<Actor> World::findActor(const std::string& name) const {
        auto it = std::find_if(m_actors.begin(), m_actors.end(),
            [&name](const std::shared_ptr<Actor>& actor) {
                return actor && actor->getActorName() == name;
            });
        return it != m_actors.end() ? *it : nullptr;
    }

    std::shared_ptr<Actor> World::findActor(Position position) const {
        return getActorAt(position);
    }

    std::weak_ptr<PlayerCharacter> World::getPlayerCharacter() const {
        return m_playerCharacter;
    }

}
