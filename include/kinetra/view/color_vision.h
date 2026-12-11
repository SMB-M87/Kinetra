#pragma once
// How a color looks with a color vision deficiency, and whether a set of colors stays apart
// for everyone (SMB-M87/Kinetra-Lab#501). Applications test every set of colors that carries
// meaning (enemy states, legend categories, force arrows) with find_clash(), and capture tools
// pass a frame through simulate() to show a scene as a deficiency sees it.
//
// The simulation is Machado, Oliveira and Fernandes (2009), "A Physiologically-based Model for
// Simulation of Color Vision Deficiency", at severity 1 (dichromacy), applied to linear-light
// sRGB. Full severity is the hardest case, so a set that passes it also passes the milder,
// anomalous forms. Distances are Euclidean in Björn Ottosson's OKLab (2020), which is close to
// perceptually even and needs no reference white.

#include <kinetra/view/input.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <optional>
#include <span>
#include <string_view>

namespace kinetra {

/// The visions a set of colors is checked for: normal, and the three dichromacies (missing
/// long-, medium- or short-wavelength cones).
enum class ColorVision { normal, protan, deutan, tritan };

inline constexpr std::array color_visions{ColorVision::normal, ColorVision::protan, ColorVision::deutan,
                                          ColorVision::tritan};

/// The vision's name in lower case, as tools take it on the command line.
constexpr std::string_view vision_name(ColorVision vision) {
    switch (vision) {
    case ColorVision::protan:
        return "protan";
    case ColorVision::deutan:
        return "deutan";
    case ColorVision::tritan:
        return "tritan";
    case ColorVision::normal:
        break;
    }
    return "normal";
}

/// The smallest OKLab distance at which two colors count as distinct. Calibrated on the
/// Okabe-Ito set, the reference for color-blind-safe categories: its seven colors are at
/// least 0.074 apart under every vision (green and reddish purple for deutans), so a set at
/// least this far apart is as safe as that reference. For scale: OKLab's lightness runs from 0
/// (black) to 1 (white), and a just-noticeable difference is about 0.02.
inline constexpr float distinct_distance = 0.07f;

/// A color in OKLab: lightness `l` in [0, 1], and the opponent axes `a` (green to red) and `b`
/// (blue to yellow).
struct Oklab {
    float l{}, a{}, b{};
};

namespace detail {

using Matrix3 = std::array<std::array<float, 3>, 3>;

/// Machado et al. (2009), table of severity 1.0, for linear RGB.
inline constexpr Matrix3 protan_matrix{{{0.152286f, 1.052583f, -0.204868f},
                                        {0.114503f, 0.786281f, 0.099216f},
                                        {-0.003882f, -0.048116f, 1.051998f}}};
inline constexpr Matrix3 deutan_matrix{{{0.367322f, 0.860646f, -0.227968f},
                                        {0.280085f, 0.672501f, 0.047413f},
                                        {-0.011820f, 0.042940f, 0.968881f}}};
inline constexpr Matrix3 tritan_matrix{{{1.255528f, -0.076749f, -0.178779f},
                                        {-0.078411f, 0.930809f, 0.147602f},
                                        {0.004733f, 0.691367f, 0.303900f}}};

inline std::array<float, 3> times(const Matrix3 &m, const std::array<float, 3> &v) {
    std::array<float, 3> out{};
    for (std::size_t row = 0; row < 3; ++row)
        out[row] = m[row][0] * v[0] + m[row][1] * v[1] + m[row][2] * v[2];
    return out;
}

} // namespace detail

/// An sRGB channel in [0, 1] as linear light, and back (the sRGB transfer function).
inline float to_linear(float channel) {
    return channel <= 0.04045f ? channel / 12.92f : std::pow((channel + 0.055f) / 1.055f, 2.4f);
}
inline float from_linear(float light) {
    return light <= 0.0031308f ? light * 12.92f : 1.055f * std::pow(light, 1 / 2.4f) - 0.055f;
}

/// How `color` looks with `vision`: unchanged for normal vision, otherwise the simulated color,
/// each channel clamped to [0, 1]. Alpha is kept.
inline Color simulate(Color color, ColorVision vision) {
    const detail::Matrix3 *matrix = nullptr;
    switch (vision) {
    case ColorVision::protan:
        matrix = &detail::protan_matrix;
        break;
    case ColorVision::deutan:
        matrix = &detail::deutan_matrix;
        break;
    case ColorVision::tritan:
        matrix = &detail::tritan_matrix;
        break;
    case ColorVision::normal:
        return color;
    }
    const auto light = detail::times(*matrix, {to_linear(color.r), to_linear(color.g), to_linear(color.b)});
    const auto channel = [&](std::size_t i) { return from_linear(std::clamp(light[i], 0.f, 1.f)); };
    return {channel(0), channel(1), channel(2), color.a};
}

/// `color` (sRGB, alpha ignored) in OKLab.
inline Oklab to_oklab(Color color) {
    const float r = to_linear(color.r), g = to_linear(color.g), b = to_linear(color.b);
    const float l = std::cbrt(0.4122214708f * r + 0.5363325363f * g + 0.0514459929f * b);
    const float m = std::cbrt(0.2119034982f * r + 0.6806995451f * g + 0.1073969566f * b);
    const float s = std::cbrt(0.0883024619f * r + 0.2817188376f * g + 0.6299787005f * b);
    return {0.2104542553f * l + 0.7936177850f * m - 0.0040720468f * s,
            1.9779984951f * l - 2.4285922050f * m + 0.4505937099f * s,
            0.0259040371f * l + 0.7827717662f * m - 0.8086757660f * s};
}

/// An OKLab color as sRGB, each channel clamped to [0, 1], with alpha `alpha`.
inline Color from_oklab(Oklab lab, float alpha = 1) {
    const auto cube = [](float x) { return x * x * x; };
    const float l = cube(lab.l + 0.3963377774f * lab.a + 0.2158037573f * lab.b);
    const float m = cube(lab.l - 0.1055613458f * lab.a - 0.0638541728f * lab.b);
    const float s = cube(lab.l - 0.0894841775f * lab.a - 1.2914855480f * lab.b);
    const auto channel = [](float light) { return from_linear(std::clamp(light, 0.f, 1.f)); };
    return {channel(4.0767416621f * l - 3.3077115913f * m + 0.2309699292f * s),
            channel(-1.2684380046f * l + 2.6097574011f * m - 0.3413193965f * s),
            channel(-0.0041960863f * l - 0.7034186147f * m + 1.7076147010f * s), alpha};
}

/// How far apart two colors look: the Euclidean distance in OKLab (alpha ignored). Black and
/// white are 1 apart.
inline float color_distance(Color first, Color second) {
    const Oklab p = to_oklab(first), q = to_oklab(second);
    return std::hypot(p.l - q.l, p.a - q.a, p.b - q.b);
}

/// The color `share` of the way from `from` to `to`, mixed in OKLab so that the lightness of a
/// ramp changes evenly (a heatmap that stays readable for every vision); `share` is clamped to
/// [0, 1] and alpha is mixed linearly.
inline Color mix_perceptual(Color from, Color to, float share) {
    const float t = std::clamp(share, 0.f, 1.f);
    const Oklab p = to_oklab(from), q = to_oklab(to);
    return from_oklab({p.l + (q.l - p.l) * t, p.a + (q.a - p.a) * t, p.b + (q.b - p.b) * t},
                      from.a + (to.a - from.a) * t);
}

/// Two colors of a set that look too much alike: their indices (`first` < `second`), the vision
/// they merge under and their distance there.
struct ColorClash {
    std::size_t first{}, second{};
    ColorVision vision{ColorVision::normal};
    float distance{};
};

/// The closest pair of `colors` under any vision of color_visions, if it is nearer than
/// `min_distance`; nothing when every pair stays apart for everyone. Fewer than two colors
/// never clash.
inline std::optional<ColorClash> find_clash(std::span<const Color> colors,
                                            float min_distance = distinct_distance) {
    std::optional<ColorClash> closest;
    for (const ColorVision vision : color_visions)
        for (std::size_t i = 0; i < colors.size(); ++i)
            for (std::size_t j = i + 1; j < colors.size(); ++j) {
                const float distance =
                    color_distance(simulate(colors[i], vision), simulate(colors[j], vision));
                if (distance < min_distance && (!closest || distance < closest->distance))
                    closest = ColorClash{i, j, vision, distance};
            }
    return closest;
}

} // namespace kinetra
