# Comments of include/kinetra/view/long_press.h

Raw material, not published: the comments removed from `include/kinetra/view/long_press.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// A long press: one finger held at rest for a while (SMB-M87/Kinetra-Lab#1053). The gestures
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// (gestures.h) say which finger rests, frame by frame, as Gestures::press and Actions::press:
````

Before: `#include <kinetra/simulation/math.h>`

## Line 4

````cpp
// one free finger, alone among the free fingers and within the tap slop, beside held on-screen
````

Before: `#include <kinetra/simulation/math.h>`

## Line 5

````cpp
// controls too. LongPress adds only the clock: it times one press by its Press::touch and fires
````

Before: `#include <kinetra/simulation/math.h>`

## Line 6

````cpp
// once when it has rested long enough. Headless: a SyntheticInput and the frames' elapsed
````

Before: `#include <kinetra/simulation/math.h>`

## Line 7

````cpp
// seconds drive every test without a window.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 8

````cpp
//
````

Before: `#include <kinetra/simulation/math.h>`

## Line 9

````cpp
// With a tap and a one-finger drag, one finger then means three things: up before the hold time,
````

Before: `#include <kinetra/simulation/math.h>`

## Line 10

````cpp
// a tap; moved past the slop, a drag; at rest for the hold time, a long press, whose lift is no
````

Before: `#include <kinetra/simulation/math.h>`

## Line 11

````cpp
// tap (released()). LongPress keeps only that tap away. The finger that pressed long can still
````

Before: `#include <kinetra/simulation/math.h>`

## Line 12

````cpp
// drag or pinch afterwards, and pressed() is cleared in the frame released() turns true. So a
````

Before: `#include <kinetra/simulation/math.h>`

## Line 13

````cpp
// caller that wants nothing more from that finger keeps LongPressed::touch itself and drops the
````

Before: `#include <kinetra/simulation/math.h>`

## Line 14

````cpp
// finger whose Finger::went_down matches it, as Evo does. "Once per touch" relies on
````

Before: `#include <kinetra/simulation/math.h>`

## Line 15

````cpp
// Actions::press never coming back for a touch that has ended, which a new touch number per
````

Before: `#include <kinetra/simulation/math.h>`

## Line 16

````cpp
// touch guarantees.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 28

````cpp
/// A press on its way to a long press, for drawing its progress.
````

Before: `struct Pressing {`

## Line 30

````cpp
/// The press (Press::touch) and where its finger is, in logical window pixels (Y down).
````

Before: `std::uint64_t touch{};`

## Line 33

````cpp
/// The share of the hold time it has rested, in [0, 1).
````

Before: `float share{};`

## Line 37

````cpp
/// A long press that fired this frame.
````

Before: `struct LongPressed {`

## Line 39

````cpp
/// The press (Press::touch) and where its finger rested, in logical window pixels (Y down).
````

Before: `std::uint64_t touch{};`

## Line 44

````cpp
/// Times the presses of Actions::press (or Gestures::press) from frame to frame. Call update()
````

Before: `class LongPress {`

## Line 45

````cpp
/// once a frame with that frame's press and the seconds since the frame before.
````

Before: `class LongPress {`

## Line 48

````cpp
/// Seconds a press rests before it presses long: 0.4 by default; a value that is not
````

Before: `explicit LongPress(double seconds = 0.4)`

## Line 49

````cpp
/// positive and finite is 0.4 too.
````

Before: `explicit LongPress(double seconds = 0.4)`

## Line 53

````cpp
/// Reads the frame's `press`, `elapsed` seconds after the previous frame (a negative or
````

Before: `std::optional<LongPressed> update(const std::optional<Press> &press, double elapsed) {`

## Line 54

````cpp
/// non-finite `elapsed` counts as zero). Returns the long press that fires this frame: once
````

Before: `std::optional<LongPressed> update(const std::optional<Press> &press, double elapsed) {`

## Line 55

````cpp
/// per touch, in the frame its press has rested `seconds` in all. The frame a press first
````

Before: `std::optional<LongPressed> update(const std::optional<Press> &press, double elapsed) {`

## Line 56

````cpp
/// shows counts no time, and a press that ends (its finger lifts, drags or gets company)
````

Before: `std::optional<LongPressed> update(const std::optional<Press> &press, double elapsed) {`

## Line 57

````cpp
/// starts from zero when another begins.
````

Before: `std::optional<LongPressed> update(const std::optional<Press> &press, double elapsed) {`

## Line 79

````cpp
// A double just below 1 can round up to 1.0f; the share stays below 1.
````

Before: `pressing_->share = std::min(static_cast<float>(held_ / seconds_), std::nextafter(1.0f, 0.0f));`

## Line 84

````cpp
/// The press on its way to a long press after the last update(); none without one.
````

Before: `const std::optional<Pressing> &pressing() const { return pressing_; }`

## Line 86

````cpp
/// The touch that pressed long, while its press lasts.
````

Before: `const std::optional<std::uint64_t> &pressed() const { return fired_; }`

## Line 88

````cpp
/// Whether the press of a long press ended in the last update(): its finger lifted, dragged
````

Before: `bool released() const { return released_; }`

## Line 89

````cpp
/// or got company. When it lifted, read_gestures() reads a tap there, and so
````

Before: `bool released() const { return released_; }`

## Line 90

````cpp
/// Actions::point.started, in this same frame; a caller drops that tap.
````

Before: `bool released() const { return released_; }`

## Line 101

````cpp
// namespace kinetra
````
