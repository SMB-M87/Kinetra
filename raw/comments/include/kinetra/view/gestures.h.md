# Comments of include/kinetra/view/gestures.h

Raw material, not published: the comments removed from `include/kinetra/view/gestures.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Gestures: what the fingers of one frame mean (a tap, a one-finger drag, a pinch). Headless:
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// read_gestures() is a pure function of one frame's Input, because each Finger carries where
````

Before: `#include <kinetra/simulation/math.h>`

## Line 4

````cpp
// it went down, where it was the frame before and how far it ever moved, so a SyntheticInput
````

Before: `#include <kinetra/simulation/math.h>`

## Line 5

````cpp
// drives every test without a window. read_actions() (actions.h) turns the gestures into the
````

Before: `#include <kinetra/simulation/math.h>`

## Line 6

````cpp
// pointer, pan and zoom.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 17

````cpp
/// Where a gesture starts, in logical window pixels.
````

Before: `struct GestureThresholds {`

## Line 19

````cpp
/// A finger that never moves farther than this from where it went down is a tap when it
````

Before: `float tap_slop{10};`

## Line 20

````cpp
/// goes up; one that does is a drag from then on.
````

Before: `float tap_slop{10};`

## Line 22

````cpp
/// How much two fingers spread apart, in logical pixels, for one zoom step: a wheel notch.
````

Before: `float pinch_step{40};`

## Line 26

````cpp
/// A finger at rest that would tap if it lifted now (Gestures::press).
````

Before: `struct Press {`

## Line 28

````cpp
/// Where it is, in logical window pixels.
````

Before: `Vec2 position{};`

## Line 30

````cpp
/// Its Finger::went_down: the same number from frame to frame while the same finger rests,
````

Before: `std::uint64_t touch{};`

## Line 31

````cpp
/// so an application can time a press (a long press) by its own clock.
````

Before: `std::uint64_t touch{};`

## Line 35

````cpp
/// The gestures of one frame.
````

Before: `struct Gestures {`

## Line 37

````cpp
/// Where a tap ended this frame: one finger, alone the whole time it touched, that went up
````

Before: `std::optional<Vec2> tap;`

## Line 38

````cpp
/// without moving past the tap slop. Fingers that took turns within the frame are each
````

Before: `std::optional<Vec2> tap;`

## Line 39

````cpp
/// alone; of two such taps, the last one down.
````

Before: `std::optional<Vec2> tap;`

## Line 41

````cpp
/// The one finger down, alone the whole time it touched and not past the tap slop: a tap in
````

Before: `std::optional<Press> press;`

## Line 42

````cpp
/// the making, or a long press if it stays. None while it drags or shares the screen.
````

Before: `std::optional<Press> press;`

## Line 44

````cpp
/// Whether one finger, the only one down, is dragging: it moved past the tap slop.
````

Before: `bool dragging{};`

## Line 46

````cpp
/// How far that finger moved since the previous frame; zero without a drag.
````

Before: `Vec2 drag{};`

## Line 48

````cpp
/// Zoom steps from the first two fingers down spreading apart (positive, as a wheel turned
````

Before: `float pinch{};`

## Line 49

````cpp
/// away from the user) or closing (negative) since the previous frame.
````

Before: `float pinch{};`

## Line 51

````cpp
/// Where the touch is, for a pointer: the tap, or else the first finger of the frame; none
````

Before: `std::optional<Vec2> at;`

## Line 52

````cpp
/// without fingers.
````

Before: `std::optional<Vec2> at;`

## Line 54

````cpp
/// Whether a finger went down, went up or moved this frame.
````

Before: `bool touched{};`

## Line 58

````cpp
/// The gestures of the frame `input`.
````

Before: `inline Gestures read_gestures(const Input &input, const GestureThresholds &thresholds = {}) {`

## Line 70

````cpp
// Fingers that took turns within one frame (one up, then the next down) are each alone.
````

Before: `const Finger *alone = nullptr;`

## Line 102

````cpp
// namespace kinetra
````
