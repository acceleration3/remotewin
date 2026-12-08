#pragma once

#include "proto/window_move.hpp"

#include <vector>

namespace rwin::guest {

// For each move, in order, whether it is the newest one for its window.
//
// Windows works through queued window positions in order, so an older move for
// the same window only delays the newest: a drag has already superseded it.
[[nodiscard]] std::vector<bool> latest_moves(const std::vector<WindowMove>& moves);

}
