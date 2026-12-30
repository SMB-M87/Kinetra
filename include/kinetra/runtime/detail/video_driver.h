#pragma once

#include <string_view>

namespace kinetra::detail {
struct DisplayEnvironment {
    bool driver_named{};
    std::string_view prefer_wayland{}, wsl_distro{}, wayland_display{};
};

constexpr bool prefers_wayland(const DisplayEnvironment &environment) {
    if (environment.driver_named)
        return false;
    if (!environment.prefer_wayland.empty())
        return environment.prefer_wayland == "1";
    return !environment.wsl_distro.empty() && !environment.wayland_display.empty();
}
}
