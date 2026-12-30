#include <kinetra/runtime/detail/video_driver.h>

#include <doctest/doctest.h>

using kinetra::detail::prefers_wayland;

TEST_CASE("only WSLg, which has a distribution's name and a Wayland display, goes to Wayland by itself") {
    CHECK(prefers_wayland({.wsl_distro = "Arch", .wayland_display = "wayland-0"}));
    CHECK_FALSE(prefers_wayland({}));
    CHECK_FALSE(prefers_wayland({.wayland_display = "wayland-0"}));
    CHECK_FALSE(prefers_wayland({.wsl_distro = "Arch"}));
}

TEST_CASE(
    "under WSLg a DISPLAY that names another X server keeps the window there, unless Wayland is asked for") {
    CHECK(prefers_wayland({.wsl_distro = "Arch", .wayland_display = "wayland-0", .x11_display = ":0"}));
    for (const char *other : {":1", ":99", "localhost:0", "172.20.0.1:0.0"}) {
        CAPTURE(other);
        CHECK_FALSE(
            prefers_wayland({.wsl_distro = "Arch", .wayland_display = "wayland-0", .x11_display = other}));
        CHECK(prefers_wayland({.prefer_wayland = "1", .x11_display = other}));
    }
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
