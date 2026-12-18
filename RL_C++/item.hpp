#pragma once
#include <string>

namespace rl {

    class Item {
    private:
        std::string m_name;

    public:
        explicit Item(std::string name);
        virtual ~Item() = default;

        const std::string& getName() const;
        virtual std::string getTypeName() const = 0;
    };

}
