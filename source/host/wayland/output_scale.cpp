#include "host/wayland/output_scale.hpp"

#include <algorithm>
#include <cmath>

namespace rwin::host {

void OutputScale::whole(int factor) noexcept { whole_ = std::max(1, factor); }

void OutputScale::mode(Size pixels) noexcept { mode_ = pixels; }

void OutputScale::logical(Size size) noexcept { logical_ = size; }

// wl_output's transforms 90, 270 and their flipped forms are the odd ones: the mode's height runs along the
// logical width.
void OutputScale::transform(int transform) noexcept { turned_ = transform % 2 != 0; }

// Rounded to wp_fractional_scale_v1's 1/120 steps, the scale the compositor will give the surface itself.
double OutputScale::value() const noexcept {
    if (mode_.empty() || logical_.empty()) return whole_;
    const int across = turned_ ? mode_.height : mode_.width;
    const double scale = std::round(static_cast<double>(across) / logical_.width * kSteps) / kSteps;
    return scale > 0.0 ? scale : whole_;
}

}
