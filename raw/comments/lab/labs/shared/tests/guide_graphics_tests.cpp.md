# Comments of labs/shared/tests/guide_graphics_tests.cpp

Raw material, not published: the comments removed from `labs/shared/tests/guide_graphics_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Tests of the shared guide (kinetra_lab/guide.h) with a window: the guide draws in the theme the
````

Before: `#include "kinetra_lab/guide.h"`

## Line 2

````cpp
// Runtime holds (Runtime::theme()), the theme a lab sets with Runtime::set_theme().
````

Before: `#include "kinetra_lab/guide.h"`

## Line 3

````cpp
// Sound cues (kinetra_lab/sound.h) hand the run's settings to the Runtime's audio.
````

Before: `#include "kinetra_lab/guide.h"`

## Line 22

````cpp
/// A catalog with the cards the guide names.
````

Before: `ui::CardCatalog test_cards() {`

## Line 30

````cpp
// namespace
````

Before: `TEST_CASE("the guide lays out and draws in the runtime's theme, and keeps it in a frame without one") {`

## Line 41

````cpp
// the corner radius of every frame the guide hands its screen
````

Before: `const auto screen = [&](ui::Frame &frame) { radii.push_back(frame.theme().metrics.corner_radius); };`

## Line 55

````cpp
// The launcher's own click reads Runtime::audio().settings().ui (SMB-M87/Kinetra#417), so the
````

Before: `kinetra::Runtime runtime("Kinetra UI sound switch", 320, 240);`

## Line 56

````cpp
// value a lab's run holds reaches the audio, off as well as on.
````

Before: `kinetra::Runtime runtime("Kinetra UI sound switch", 320, 240);`

## Line 70

````cpp
// A launcher preview's silent queue leaves the runtime's switch as it is.
````

Before: `const auto preview = std::make_shared<kinetra::SoundSettings>();`

## Line 91

````cpp
// The SOUND row switches the shared value; the next render applies it.
````

Before: `settings->on = false;`
