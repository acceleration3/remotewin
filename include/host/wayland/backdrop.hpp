#pragma once

#include "host/geometry/box.hpp"
#include "host/wayland/shm_buffer.hpp"

#include <cstdint>

struct wl_subsurface;
struct wl_surface;
struct wp_viewport;

namespace rwin::host {

class Seat;
struct SurfaceKit;

class Backdrop {
public:
    Backdrop(const SurfaceKit& kit, wl_surface* parent, std::uint8_t alpha);
    ~Backdrop();

    Backdrop(const Backdrop&) = delete;
    Backdrop& operator=(const Backdrop&) = delete;
    Backdrop(Backdrop&&) = delete;
    Backdrop& operator=(Backdrop&&) = delete;

    void cover(const Box& area);
    [[nodiscard]] std::uint8_t alpha() const noexcept { return alpha_; }
    void repaint_with_parent();

private:
    Seat& seat_;
    std::uint8_t alpha_;
    ShmBuffer black_;
    wl_surface* surface_;
    wl_subsurface* subsurface_;
    wp_viewport* viewport_;
    Box area_;
};

}
