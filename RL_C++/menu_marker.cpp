#include "menu_marker.hpp"

namespace rl {

    std::string selectionMarker(bool selected, bool available) {
        if (!selected) {
            return "[ ]";
        }

        return available ? "[+]" : "[-]";
    }

}
