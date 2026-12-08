#include "guest/windows/latest_moves.hpp"

#include <cstdio>
#include <vector>

namespace {

int failures = 0;

void check(bool ok, const char* label) {
    if (ok) return;
    std::printf("FAIL: %s\n", label);
    ++failures;
}

using rwin::Rect;
using rwin::WindowId;
using rwin::WindowMove;
using rwin::guest::latest_moves;

WindowMove move(WindowId window, int width) {
    return WindowMove{window, Rect{0, 0, static_cast<std::uint32_t>(width), 600}};
}

void keeps_every_move_when_each_window_is_different() {
    const WindowId first{1, 1};
    const WindowId second{2, 1};
    const std::vector<WindowMove> moves{move(first, 800), move(second, 900)};
    check(latest_moves(moves) == std::vector<bool>{true, true}, "different windows all stay");
}

void drops_superseded_moves_of_the_same_window() {
    const WindowId window{1, 1};
    const WindowId other{2, 1};
    const std::vector<WindowMove> moves{move(window, 800), move(other, 900), move(window, 810),
                                        move(window, 820)};
    check(latest_moves(moves) == std::vector<bool>{false, true, false, true},
          "only the newest move of each window stays");
}

void keeps_a_move_that_comes_back_after_another_window() {
    const WindowId first{1, 1};
    const WindowId second{2, 1};
    const std::vector<WindowMove> moves{move(first, 800), move(second, 900), move(first, 850)};
    check(latest_moves(moves) == std::vector<bool>{false, true, true},
          "a window's newest move is kept wherever it is in the batch");
}

void no_moves_nothing_to_keep() {
    check(latest_moves({}).empty(), "an empty batch stays empty");
}

}

int main() {
    keeps_every_move_when_each_window_is_different();
    drops_superseded_moves_of_the_same_window();
    keeps_a_move_that_comes_back_after_another_window();
    no_moves_nothing_to_keep();
    if (failures == 0) std::printf("latest_moves: all passed\n");
    return failures == 0 ? 0 : 1;
}
