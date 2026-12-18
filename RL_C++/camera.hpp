#pragma once
#include "position.hpp"
#include <memory>

namespace rl {

    class World;
    class Actor;

    class Camera {
    private:
        Position m_position;
        int m_width;
        int m_height;
        std::weak_ptr<Actor> m_trackedActor;

    public:
        Camera(Position startPos, int width, int height);

        void refresh(const World& world);
        bool isVisible(Position position) const;
        void setTrackedActor(const std::weak_ptr<Actor>& actor);
    };

}
