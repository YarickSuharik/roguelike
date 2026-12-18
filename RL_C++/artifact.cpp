#include "artifact.hpp"
#include <utility>

namespace rl {

    Artifact::Artifact(std::string name)
        : Equipment(std::move(name)) {}

    std::string Artifact::getTypeName() const {
        return "Artifact";
    }

}
