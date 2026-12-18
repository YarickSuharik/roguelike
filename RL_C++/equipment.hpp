#pragma once
#include "item.hpp"

namespace rl {

    class Equipment : public Item {
    private:
        int m_actionPoints = 1;

    public:
        explicit Equipment(std::string name);

        int getActionPoints() const;
        void setActionPoints(int actionPoints);
    };

}
