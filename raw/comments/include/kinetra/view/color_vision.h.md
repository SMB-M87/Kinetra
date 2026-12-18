# Comments of include/kinetra/view/color_vision.h

Raw material, not published: the comments removed from `include/kinetra/view/color_vision.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// How a color looks with a color vision deficiency, and whether a set of colors stays apart
````

Before: `#include <kinetra/view/input.h>`

## Line 3

````cpp
// for everyone (SMB-M87/Kinetra-Lab#501). Applications test every set of colors that carries
````

Before: `#include <kinetra/view/input.h>`

## Line 4

````cpp
// meaning (enemy states, legend categories, force arrows) with find_clash(), and capture tools
````

Before: `#include <kinetra/view/input.h>`

## Line 5

````cpp
// pass a frame through simulate() to show a scene as a deficiency sees it.
````

Before: `#include <kinetra/view/input.h>`

## Line 6

````cpp
//
````

Before: `#include <kinetra/view/input.h>`

## Line 7

````cpp
// The simulation is Machado, Oliveira and Fernandes (2009), "A Physiologically-based Model for
````

Before: `#include <kinetra/view/input.h>`

## Line 8

````cpp
// Simulation of Color Vision Deficiency", at severity 1 (dichromacy), applied to linear-light
````

Before: `#include <kinetra/view/input.h>`

## Line 9

````cpp
// sRGB. Full severity is the hardest case, so a set that passes it also passes the milder,
````

Before: `#include <kinetra/view/input.h>`

## Line 10

````cpp
// anomalous forms. Distances are Euclidean in Björn Ottosson's OKLab (2020), which is close to
````

Before: `#include <kinetra/view/input.h>`

## Line 11

````cpp
// perceptually even and needs no reference white.
````

Before: `#include <kinetra/view/input.h>`

## Line 25

````cpp
/// The visions a set of colors is checked for: normal, and the three dichromacies (missing
````

Before: `enum class ColorVision { normal, protan, deutan, tritan };`

## Line 26

````cpp
/// long-, medium- or short-wavelength cones).
````

Before: `enum class ColorVision { normal, protan, deutan, tritan };`

## Line 32

````cpp
/// The vision's name in lower case, as tools take it on the command line.
````

Before: `constexpr std::string_view vision_name(ColorVision vision) {`

## Line 47

````cpp
/// The smallest OKLab distance at which two colors count as distinct. Calibrated on the
````

Before: `inline constexpr float distinct_distance = 0.07f;`

## Line 48

````cpp
/// Okabe-Ito set, the reference for color-blind-safe categories: its seven colors are at
````

Before: `inline constexpr float distinct_distance = 0.07f;`

## Line 49

````cpp
/// least 0.074 apart under every vision (green and reddish purple for deutans), so a set at
````

Before: `inline constexpr float distinct_distance = 0.07f;`

## Line 50

````cpp
/// least this far apart is as safe as that reference. For scale: OKLab's lightness runs from 0
````

Before: `inline constexpr float distinct_distance = 0.07f;`

## Line 51

````cpp
/// (black) to 1 (white), and a just-noticeable difference is about 0.02.
````

Before: `inline constexpr float distinct_distance = 0.07f;`

## Line 54

````cpp
/// A color in OKLab: lightness `l` in [0, 1], and the opponent axes `a` (green to red) and `b`
````

Before: `struct Oklab {`

## Line 55

````cpp
/// (blue to yellow).
````

Before: `struct Oklab {`

## Line 64

````cpp
/// Machado et al. (2009), table of severity 1.0, for linear RGB.
````

Before: `inline constexpr Matrix3 protan_matrix{{{0.152286f, 1.052583f, -0.204868f},`

## Line 82

````cpp
// namespace detail
````

Before: `inline float to_linear(float channel) {`

## Line 84

````cpp
/// An sRGB channel in [0, 1] as linear light, and back (the sRGB transfer function).
````

Before: `inline float to_linear(float channel) {`

## Line 92

````cpp
/// How `color` looks with `vision`: unchanged for normal vision, otherwise the simulated color,
````

Before: `inline Color simulate(Color color, ColorVision vision) {`

## Line 93

````cpp
/// each channel clamped to [0, 1]. Alpha is kept.
````

Before: `inline Color simulate(Color color, ColorVision vision) {`

## Line 114

````cpp
/// `color` (sRGB, alpha ignored) in OKLab.
````

Before: `inline Oklab to_oklab(Color color) {`

## Line 125

````cpp
/// An OKLab color as sRGB, each channel clamped to [0, 1], with alpha `alpha`.
````

Before: `inline Color from_oklab(Oklab lab, float alpha = 1) {`

## Line 137

````cpp
/// How far apart two colors look: the Euclidean distance in OKLab (alpha ignored). Black and
````

Before: `inline float color_distance(Color first, Color second) {`

## Line 138

````cpp
/// white are 1 apart.
````

Before: `inline float color_distance(Color first, Color second) {`

## Line 144

````cpp
/// The color `share` of the way from `from` to `to`, mixed in OKLab so that the lightness of a
````

Before: `inline Color mix_perceptual(Color from, Color to, float share) {`

## Line 145

````cpp
/// ramp changes evenly (a heatmap that stays readable for every vision); `share` is clamped to
````

Before: `inline Color mix_perceptual(Color from, Color to, float share) {`

## Line 146

````cpp
/// [0, 1] and alpha is mixed linearly.
````

Before: `inline Color mix_perceptual(Color from, Color to, float share) {`

## Line 154

````cpp
/// Two colors of a set that look too much alike: their indices (`first` < `second`), the vision
````

Before: `struct ColorClash {`

## Line 155

````cpp
/// they merge under and their distance there.
````

Before: `struct ColorClash {`

## Line 162

````cpp
/// The closest pair of `colors` under any vision of color_visions, if it is nearer than
````

Before: `inline std::optional<ColorClash> find_clash(std::span<const Color> colors,`

## Line 163

````cpp
/// `min_distance`; nothing when every pair stays apart for everyone. Fewer than two colors
````

Before: `inline std::optional<ColorClash> find_clash(std::span<const Color> colors,`

## Line 164

````cpp
/// never clash.
````

Before: `inline std::optional<ColorClash> find_clash(std::span<const Color> colors,`

## Line 179

````cpp
// namespace kinetra
````
