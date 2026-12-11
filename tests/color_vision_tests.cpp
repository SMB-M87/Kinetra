// Window-free tests for include/kinetra/view/color_vision.h: the simulation of the three
// dichromacies, OKLab distances and mixes, the clash check (SMB-M87/Kinetra-Lab#501), and that
// the default theme's colors with a meaning pass it. Part of kinetra_ui_layout_tests.
#include <kinetra/view/color_vision.h>
#include <kinetra/view/ui/theme.h>

#include <doctest/doctest.h>

#include <array>

using kinetra::Color;
using kinetra::ColorVision;

namespace {
void check_color(Color actual, Color expected) {
    CHECK(actual.r == doctest::Approx(expected.r).epsilon(0.002));
    CHECK(actual.g == doctest::Approx(expected.g).epsilon(0.002));
    CHECK(actual.b == doctest::Approx(expected.b).epsilon(0.002));
    CHECK(actual.a == expected.a);
}
} // namespace

TEST_CASE("the sRGB transfer function goes there and back") {
    for (const float channel : {0.f, 0.02f, 0.04045f, 0.2f, 0.5f, 0.9f, 1.f})
        CHECK(kinetra::from_linear(kinetra::to_linear(channel)) == doctest::Approx(channel).epsilon(1e-5));
    CHECK(kinetra::to_linear(0.5f) == doctest::Approx(0.21404f).epsilon(1e-4));
}

TEST_CASE("normal vision changes nothing, and greys stay grey under every vision") {
    const Color orange{1, 0.65f, 0, 0.5f};
    check_color(kinetra::simulate(orange, ColorVision::normal), orange);
    for (const ColorVision vision : kinetra::color_visions)
        for (const float level : {0.f, 0.25f, 0.6f, 1.f}) {
            CAPTURE(kinetra::vision_name(vision));
            const Color grey{level, level, level};
            check_color(kinetra::simulate(grey, vision), grey);
        }
}

TEST_CASE("pure red and green look as Machado et al. (2009) predict at full severity") {
    // Expected values: the paper's severity-1 matrices on linear sRGB, clamped and encoded again.
    check_color(kinetra::simulate({1, 0, 0}, ColorVision::protan), {0.4266f, 0.3727f, 0});
    check_color(kinetra::simulate({0, 1, 0}, ColorVision::protan), {1, 0.8994f, 0});
    check_color(kinetra::simulate({1, 0, 0}, ColorVision::deutan), {0.6401f, 0.5658f, 0});
    check_color(kinetra::simulate({0, 1, 0}, ColorVision::deutan), {0.9361f, 0.8392f, 0.2292f});
    check_color(kinetra::simulate({1, 0, 0}, ColorVision::tritan), {1, 0, 0.0584f});
    check_color(kinetra::simulate({0, 1, 0}, ColorVision::tritan), {0, 0.9689f, 0.8496f});
}

TEST_CASE("OKLab matches Ottosson's reference and its distance runs from black to white") {
    const auto red = kinetra::to_oklab({1, 0, 0});
    CHECK(red.l == doctest::Approx(0.62796f).epsilon(1e-3));
    CHECK(red.a == doctest::Approx(0.22486f).epsilon(1e-3));
    CHECK(red.b == doctest::Approx(0.12585f).epsilon(1e-3));
    CHECK(kinetra::color_distance({0, 0, 0}, {1, 1, 1}) == doctest::Approx(1).epsilon(1e-3));
    CHECK(kinetra::color_distance({0.3f, 0.6f, 0.9f}, {0.3f, 0.6f, 0.9f}) == 0);
    check_color(kinetra::from_oklab(kinetra::to_oklab({0.3f, 0.6f, 0.9f})), {0.3f, 0.6f, 0.9f});
}

TEST_CASE("a perceptual mix ends at its colors and its lightness rises evenly") {
    const Color dark{0.13f, 0.15f, 0.2f}, hot{1, 0.8f, 0.3f};
    check_color(kinetra::mix_perceptual(dark, hot, 0), dark);
    check_color(kinetra::mix_perceptual(dark, hot, 1), hot);
    check_color(kinetra::mix_perceptual(dark, hot, 2), hot);
    const float low = kinetra::to_oklab(dark).l, high = kinetra::to_oklab(hot).l;
    for (const float share : {0.25f, 0.5f, 0.75f})
        CHECK(kinetra::to_oklab(kinetra::mix_perceptual(dark, hot, share)).l ==
              doctest::Approx(low + (high - low) * share).epsilon(0.01));
}

TEST_CASE("a clash names the closest pair and the vision it merges under") {
    // Dotio's enemy states before #501: pursue (orange) and recover (green) merge for deutans,
    // attack and kamikaze for normal, deutan and tritan vision.
    const std::array states{Color{0, 0.5f, 1}, Color{1, 0.65f, 0}, Color{1, 0, 0}, Color{0, 1, 0},
                            Color{1, 0.3f, 0.3f}};
    const auto clash = kinetra::find_clash(states);
    REQUIRE(clash);
    CHECK(clash->first == 2);
    CHECK(clash->second == 4);
    CHECK(clash->vision == ColorVision::deutan);
    CHECK(clash->distance < kinetra::distinct_distance);

    const std::array pursue_recover{Color{1, 0.65f, 0}, Color{0, 1, 0}};
    const auto merged = kinetra::find_clash(pursue_recover);
    REQUIRE(merged);
    CHECK(merged->vision == ColorVision::deutan);
    CHECK(kinetra::color_distance(pursue_recover[0], pursue_recover[1]) > 0.25f);
}

TEST_CASE("a set that stays apart for everyone has no clash") {
    // The Okabe-Ito hues without black: the reference distinct_distance is calibrated on.
    const std::array okabe_ito{Color{0.90f, 0.62f, 0},     Color{0.34f, 0.71f, 0.91f}, Color{0, 0.62f, 0.45f},
                               Color{0.94f, 0.89f, 0.26f}, Color{0, 0.45f, 0.70f},     Color{0.84f, 0.37f, 0},
                               Color{0.80f, 0.47f, 0.65f}};
    CHECK_FALSE(kinetra::find_clash(okabe_ito));
    CHECK(kinetra::find_clash(okabe_ito, 0.08f));
    CHECK_FALSE(kinetra::find_clash(std::span<const Color>{}));
    CHECK_FALSE(kinetra::find_clash(std::array{Color{1, 0, 0}}));
}

TEST_CASE("the default theme's colors with a meaning stay apart for every vision") {
    constexpr auto theme = kinetra::ui::default_theme();
    const auto &c = theme.colors;
    const auto report = [](std::optional<kinetra::ColorClash> clash) {
        if (clash)
            MESSAGE("colors " << clash->first << " and " << clash->second << " merge for "
                              << kinetra::vision_name(clash->vision) << " at " << clash->distance);
        return !clash;
    };
    CHECK(report(kinetra::find_clash(c.categories)));
    CHECK(report(kinetra::find_clash(std::array{c.on, c.warning, c.danger})));
    // A legend swatch is small, so it stands well clear of the panel it is drawn on: more than
    // four times distinct_distance (the darkest, Okabe-Ito's blue, is about 0.34 away).
    constexpr float swatch_contrast = 0.3f;
    for (const Color category : c.categories)
        for (const ColorVision vision : kinetra::color_visions)
            CHECK(kinetra::color_distance(kinetra::simulate(category, vision),
                                          kinetra::simulate(c.surface, vision)) > swatch_contrast);
}
