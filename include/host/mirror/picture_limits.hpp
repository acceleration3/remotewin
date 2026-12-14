#pragma once

#include "host/geometry/size.hpp"
#include "host/link/guest_window.hpp"
#include "proto/min_max.hpp"

#include <optional>

namespace rwin::host {
struct PictureLimits {
    Size smallest;
    // The most the guest can make the picture: its own maximum, and never more than its work area.
    Size largest;
    // The maximum the application itself set, where it is under the work area; 0 where it set none.
    // Only this is a maximum of the window. The work area is the guest's and not the window's: a
    // surface larger than it shows the picture inside, as a tiled one does, and a compositor told
    // that it is the window's maximum will not tile the window into a larger place.
    Size own_largest;

    [[nodiscard]] bool operator==(const PictureLimits&) const noexcept = default;

    [[nodiscard]] static PictureLimits of(const std::optional<MinMax>& limits, const GuestWindow::Margins& margins,
                                          Size padding, Size work_area) noexcept;
};

}
