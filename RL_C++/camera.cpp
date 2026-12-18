#include "camera.hpp"
#include "world.hpp"
#include "actor.hpp"
#include <cstdlib>
#include <iostream>
#include <vector>

namespace rl {

    Camera::Camera(Position startPos, int width, int height)
        : m_position(startPos), m_width(width), m_height(height) {}

    void Camera::refresh(const World& world) {
        int startX = m_position.x;
        int startY = m_position.y;

        if (auto tracked = m_trackedActor.lock()) {
            Position targetPos = tracked->getActorLocation();
            startX = targetPos.x - (m_width / 2);
            startY = targetPos.y - (m_height / 2);
        }

        std::vector<std::string> snapshot(
            static_cast<std::size_t>(m_width) * static_cast<std::size_t>(m_height),
            " "
        );

        for (int y = 0; y < m_height; ++y) {
            for (int x = 0; x < m_width; ++x) {
                Position worldPos(startX + x, startY + y);
                snapshot[static_cast<std::size_t>(y) * static_cast<std::size_t>(m_width) + static_cast<std::size_t>(x)] =
                    world.getTileAt(worldPos);
            }
        }

        for (const auto& actor : world.getActors()) {
            Position actorPos = actor->getActorLocation();
            int x = actorPos.x - startX;
            int y = actorPos.y - startY;

            if (x >= 0 && x < m_width && y >= 0 && y < m_height) {
                snapshot[static_cast<std::size_t>(y) * static_cast<std::size_t>(m_width) + static_cast<std::size_t>(x)] =
                    actor->getSymbol();
            }
        }

        std::string frame;
        frame.reserve(static_cast<std::size_t>(m_height) *
                      (static_cast<std::size_t>(m_width) * 3 + 1));

        for (int y = 0; y < m_height; ++y) {
            for (int x = 0; x < m_width; ++x) {
                frame += snapshot[static_cast<std::size_t>(y) * static_cast<std::size_t>(m_width) +
                                  static_cast<std::size_t>(x)];
            }
            frame += '\n';
        }

        system("cls");
        std::cout << frame;
    }

    bool Camera::isVisible(Position position) const {
        int startX = m_position.x;
        int startY = m_position.y;

        if (auto tracked = m_trackedActor.lock()) {
            Position targetPos = tracked->getActorLocation();
            startX = targetPos.x - (m_width / 2);
            startY = targetPos.y - (m_height / 2);
        }

        return position.x >= startX && position.x < startX + m_width &&
               position.y >= startY && position.y < startY + m_height;
    }

    void Camera::setTrackedActor(const std::weak_ptr<Actor>& actor) {
        m_trackedActor = actor;
    }

}
