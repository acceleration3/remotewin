#pragma once

#include "host/geometry/size.hpp"

namespace rwin::host {
// An output's scale as known before the compositor gives a surface its own. wl_output says only a whole number,
// which rounds 1.25 up to 2; a window first shown at that scale is half its size, and a compositor that keeps a
// floating window at the size it was first shown then asks the guest window to shrink to it. The current mode's
// pixels over xdg-output's logical size is the fractional scale, and is used whenever both are known.
class OutputScale {
public:
    void whole(int factor) noexcept;
    void mode(Size pixels) noexcept;
    void logical(Size size) noexcept;
    void transform(int transform) noexcept;

    [[nodiscard]] double value() const noexcept;

private:
    static constexpr double kSteps = 120.0;

    int whole_ = 1;
    Size mode_;
    Size logical_;
    bool turned_ = false;
};

}
