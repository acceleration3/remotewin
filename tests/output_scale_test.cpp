#include "host/wayland/output_scale.hpp"

#include <cstdio>

namespace {

int failures = 0;

void check(bool condition, const char* what) {
    if (condition) return;
    std::printf("FAIL: %s\n", what);
    ++failures;
}

using rwin::host::OutputScale;
using rwin::host::Size;

constexpr int kTurned = 1;
constexpr int kTurnedFlipped = 7;

void a_fractional_output_is_its_pixels_over_its_logical_size() {
    OutputScale scale;
    scale.whole(2);
    scale.mode(Size{1600, 900});
    scale.logical(Size{1280, 720});
    check(scale.value() == 1.25, "1600 pixels shown as 1280 is 1.25, not the whole 2 wl_output says");
    scale.mode(Size{3840, 2160});
    scale.logical(Size{2560, 1440});
    check(scale.value() == 1.5, "a 4K screen at 1.5");
}

void an_output_without_its_logical_size_is_its_whole_number() {
    OutputScale scale;
    scale.whole(2);
    check(scale.value() == 2.0, "nothing but wl_output's number");
    scale.mode(Size{1600, 900});
    check(scale.value() == 2.0, "a mode alone is not a scale");
    OutputScale fresh;
    fresh.whole(0);
    check(fresh.value() == 1.0, "a whole number below 1 is 1");
}

void a_turned_output_measures_its_mode_height_across() {
    OutputScale scale;
    scale.mode(Size{3840, 2160});
    scale.logical(Size{1440, 2560});
    scale.transform(kTurned);
    check(scale.value() == 1.5, "turned a quarter, the mode's height runs across");
    scale.transform(kTurnedFlipped);
    check(scale.value() == 1.5, "and flipped too");
    scale.transform(0);
    scale.logical(Size{2560, 1440});
    check(scale.value() == 1.5, "upright again, the width");
}

void an_odd_logical_size_rounds_to_the_compositors_steps() {
    OutputScale scale;
    scale.mode(Size{2560, 1440});
    scale.logical(Size{1925, 1083});
    check(scale.value() == 160.0 / 120.0, "2560 over 1925 is the 1/120 step 1.333, as wp_fractional_scale gives");
}

}

int main() {
    a_fractional_output_is_its_pixels_over_its_logical_size();
    an_output_without_its_logical_size_is_its_whole_number();
    a_turned_output_measures_its_mode_height_across();
    an_odd_logical_size_rounds_to_the_compositors_steps();
    if (failures == 0) std::printf("output scale: all passed\n");
    return failures == 0 ? 0 : 1;
}
