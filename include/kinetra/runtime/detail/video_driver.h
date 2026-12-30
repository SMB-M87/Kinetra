#pragma once

#include <string_view>

namespace kinetra::detail {
inline constexpr std::string_view wslg_x11_display = ":0";

struct DisplayEnvironment {
    bool driver_named{};
    std::string_view prefer_wayland{}, wsl_distro{}, wayland_display{}, x11_display{};
};

constexpr bool prefers_wayland(const DisplayEnvironment &environment) {
    if (environment.driver_named)
        return false;
    if (!environment.prefer_wayland.empty())
        return environment.prefer_wayland == "1";
    const bool own_x11_display =
        environment.x11_display.empty() || environment.x11_display == wslg_x11_display;
    return !environment.wsl_distro.empty() && !environment.wayland_display.empty() && own_x11_display;
}
}
