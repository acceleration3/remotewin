#include "guest/windows/latest_moves.hpp"

#include <algorithm>

namespace rwin::guest {

std::vector<bool> latest_moves(const std::vector<WindowMove>& moves) {
    std::vector<bool> latest(moves.size(), true);
    std::vector<WindowId> seen;
    for (std::size_t i = moves.size(); i-- > 0;) {
        const WindowId window = moves[i].window;
        if (std::find(seen.begin(), seen.end(), window) != seen.end()) {
            latest[i] = false;
            continue;
        }
        seen.push_back(window);
    }
    return latest;
}

}
