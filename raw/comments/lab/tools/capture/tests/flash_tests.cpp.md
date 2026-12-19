# Comments of tools/capture/tests/flash_tests.cpp

Raw material, not published: the comments removed from `tools/capture/tests/flash_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The flash check of calm mode (SMB-M87/Kinetra-Lab#501): every lab, started as the launcher
````

Before: `#include "capture/scenes/scenes.h"`

## Line 2

````cpp
// starts it, with CALM MODE clicked on in its settings panel, draws its first seconds without a
````

Before: `#include "capture/scenes/scenes.h"`

## Line 3

````cpp
// flash. A flash is a rise and a fall of the frame's mean luminance by more than a tenth; more
````

Before: `#include "capture/scenes/scenes.h"`

## Line 4

````cpp
// than kinetra::calm_flashes_per_second of them in any second fails (WCAG 2.2, success
````

Before: `#include "capture/scenes/scenes.h"`

## Line 5

````cpp
// criterion 2.3.1). Renders through the capture stage, so it needs a window (headless works).
````

Before: `#include "capture/scenes/scenes.h"`

## Line 25

````cpp
/// Share of a frame's mean luminance that a change must exceed to count.
````

Before: `constexpr float flash_change = 0.10f;`

## Line 28

````cpp
/// Mean relative luminance of the frame the Runtime read back last (linear sRGB, Rec. 709
````

Before: `float mean_luminance(const kinetra::Runtime &runtime) {`

## Line 29

````cpp
/// weights, as WCAG defines it).
````

Before: `float mean_luminance(const kinetra::Runtime &runtime) {`

## Line 45

````cpp
/// The most flashes in any `per_second` consecutive frames of `means`: a flash is two changes
````

Before: `int busiest_second(const std::vector<float> &means, int per_second) {`

## Line 46

````cpp
/// in turn of the mean by more than flash_change of the brighter frame, so a change counts half.
````

Before: `int busiest_second(const std::vector<float> &means, int per_second) {`

## Line 64

````cpp
/// Starts `variant` on a stage, clicks CALM MODE on and returns the mean luminance of every
````

Before: `std::vector<float> calm_frames(launcher::Variant variant, double seconds) {`

## Line 65

````cpp
/// step of its first `seconds`.
````

Before: `std::vector<float> calm_frames(launcher::Variant variant, double seconds) {`

## Line 69

````cpp
// i4sim opens on its blueprint screen, which has no settings panel: it runs the captured
````

Before: `if (variant == launcher::Variant::i4sim)`

## Line 70

````cpp
// blueprint, as the screenshots do.
````

Before: `if (variant == launcher::Variant::i4sim)`

## Line 81

````cpp
// The session applied the setting the click turned on (kinetra_lab::apply_accessibility).
````

Before: `REQUIRE_FALSE(runtime.theme().motion.flashes);`

## Line 88

````cpp
// namespace
````

Before: `TEST_CASE("the busiest second counts a rise and a fall of more than a tenth as one flash") {`

## Line 93

````cpp
// Ten flashes a second: the mean jumps between two levels every three frames.
````

Before: `std::vector<float> flicker;`

## Line 98

````cpp
// A change of a twentieth is no flash, however often.
````

Before: `std::vector<float> shimmer;`
