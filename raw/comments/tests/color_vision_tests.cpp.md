# Comments of tests/color_vision_tests.cpp

Raw material, not published: the comments removed from `tests/color_vision_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for include/kinetra/view/color_vision.h: the simulation of the three
````

Before: `#include <kinetra/view/color_vision.h>`

## Line 2

````cpp
// dichromacies, OKLab distances and mixes, the clash check (SMB-M87/Kinetra-Lab#501), and that
````

Before: `#include <kinetra/view/color_vision.h>`

## Line 3

````cpp
// the default theme's colors with a meaning pass it. Part of kinetra_ui_layout_tests.
````

Before: `#include <kinetra/view/color_vision.h>`

## Line 21

````cpp
// namespace
````

Before: `TEST_CASE("the sRGB transfer function goes there and back") {`

## Line 41

````cpp
// Expected values: the paper's severity-1 matrices on linear sRGB, clamped and encoded again.
````

Before: `check_color(kinetra::simulate({1, 0, 0}, ColorVision::protan), {0.4266f, 0.3727f, 0});`

## Line 72

````cpp
// Dotio's enemy states before #501: pursue (orange) and recover (green) merge for deutans,
````

Before: `const std::array states{Color{0, 0.5f, 1}, Color{1, 0.65f, 0}, Color{1, 0, 0}, Color{0, 1, 0},`

## Line 73

````cpp
// attack and kamikaze for normal, deutan and tritan vision.
````

Before: `const std::array states{Color{0, 0.5f, 1}, Color{1, 0.65f, 0}, Color{1, 0, 0}, Color{0, 1, 0},`

## Line 91

````cpp
// The Okabe-Ito hues without black: the reference distinct_distance is calibrated on.
````

Before: `const std::array okabe_ito{Color{0.90f, 0.62f, 0},     Color{0.34f, 0.71f, 0.91f}, Color{0, 0.62f, 0.45f},`

## Line 112

````cpp
// A legend swatch is small, so it stands well clear of the panel it is drawn on: more than
````

Before: `constexpr float swatch_contrast = 0.3f;`

## Line 113

````cpp
// four times distinct_distance (the darkest, Okabe-Ito's blue, is about 0.34 away).
````

Before: `constexpr float swatch_contrast = 0.3f;`
