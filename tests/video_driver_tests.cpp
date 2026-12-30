#include <kinetra/runtime/detail/video_driver.h>

#include <doctest/doctest.h>

using kinetra::detail::prefers_wayland;

TEST_CASE("only WSLg, which has a distribution's name and a Wayland display, goes to Wayland by itself") {
    CHECK(prefers_wayland({.wsl_distro = "Arch", .wayland_display = "wayland-0"}));
    CHECK_FALSE(prefers_wayland({}));
    CHECK_FALSE(prefers_wayland({.wayland_display = "wayland-0"}));
    CHECK_FALSE(prefers_wayland({.wsl_distro = "Arch"}));
}

TEST_CASE("KINETRA_PREFER_WAYLAND turns the preference on with 1 and off with anything else") {
    CHECK(prefers_wayland({.prefer_wayland = "1"}));
    for (const char *off : {"0", "no", "11"}) {
        CAPTURE(off);
        CHECK_FALSE(
            prefers_wayland({.prefer_wayland = off, .wsl_distro = "Arch", .wayland_display = "wayland-0"}));
    }
}

TEST_CASE("a driver that is named already is never overruled") {
    CHECK_FALSE(prefers_wayland({.driver_named = true, .prefer_wayland = "1"}));
    CHECK_FALSE(
        prefers_wayland({.driver_named = true, .wsl_distro = "Arch", .wayland_display = "wayland-0"}));
}
