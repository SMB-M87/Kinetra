# Comments of tests/ui_touch_controls_tests.cpp

Raw material, not published: the comments removed from `tests/ui_touch_controls_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Tests for the on-screen controls (include/kinetra/runtime/ui/touch_controls.h): a stick's
````

Before: `#include <kinetra/runtime/ui/touch_controls.h>`

## Line 2

````cpp
// direction and dead zone, two sticks held by two fingers at once, a button's start and hold,
````

Before: `#include <kinetra/runtime/ui/touch_controls.h>`

## Line 3

````cpp
// a finger that keeps its control until it lifts, and controls shown only while touch is the
````

Before: `#include <kinetra/runtime/ui/touch_controls.h>`

## Line 4

````cpp
// last device. Every frame comes from a SyntheticInput; no window.
````

Before: `#include <kinetra/runtime/ui/touch_controls.h>`

## Line 28

````cpp
/// A window 400 logical pixels square: touch_scale() is 1, so a stick's radius is 48 and its
````

Before: `constexpr Vec2 viewport{400, 400};`

## Line 29

````cpp
/// middle 72 pixels from its corner's edges; a button above the bottom-right stick sits at
````

Before: `constexpr Vec2 viewport{400, 400};`

## Line 30

````cpp
/// (350, 240).
````

Before: `constexpr Vec2 viewport{400, 400};`

## Line 34

````cpp
/// Frames of one device read through one set of controls, each with the frame before.
````

Before: `struct Reader {`

## Line 46

````cpp
/// A tap in the middle of the window: touch becomes the last device, so the controls show.
````

Before: `void show() {`

## Line 57

````cpp
// namespace
````

Before: `TEST_CASE("the controls sit in their corners, stacked upward") {`

## Line 75

````cpp
// Hidden, a finger on a stick does not take it: the user cannot see it.
````

Before: `reader.device.touch_down(1, left_stick);`

## Line 79

````cpp
// touch is now the last device
````

Before: `reader.device.touch_up(1);`

## Line 85

````cpp
// the keyboard works as without controls
````

Before: `CHECK(keys.device == Device::keyboard);`

## Line 97

````cpp
// within the dead zone (7.2 pixels)
````

Before: `actions = reader.frame();`

## Line 101

````cpp
// half way up
````

Before: `actions = reader.frame();`

## Line 105

````cpp
// past the ring: full right
````

Before: `actions = reader.frame();`

## Line 109

````cpp
// The finger never pans, taps or moves the pointer.
````

Before: `CHECK(actions.pan == Vec2{});`

## Line 117

````cpp
// its lift is no tap
````

Before: `CHECK_FALSE(reader.controls.holds(1));`

## Line 129

````cpp
// aims down (Y up)
````

Before: `CHECK(actions[Play::fire].held);`

## Line 132

````cpp
// two fingers, no pinch
````

Before: `reader.device.touch_move(2, right_stick + Vec2{48, 0});`

## Line 135

````cpp
// fires while held
````

Before: `CHECK_FALSE(actions[Play::fire].started);`

## Line 143

````cpp
// the other stick holds on
````

Before: `}`

## Line 149

````cpp
// within its reach
````

Before: `auto actions = reader.frame();`

## Line 153

````cpp
// sliding off keeps it
````

Before: `actions = reader.frame();`

## Line 168

````cpp
// Within reach of both the button (31 of its 32.5) and the fire stick (59.7 of its 60),
````

Before: `constexpr Vec2 between{342.5f, 270};`

## Line 169

````cpp
// nearer the button.
````

Before: `constexpr Vec2 between{342.5f, 270};`

## Line 182

````cpp
// the button is taken: the stick is the nearest free
````

Before: `actions = reader.frame();`

## Line 216

````cpp
// the control still holds
````

Before: `reader.device.touch_tap(3, {150, 60});`

## Line 217

````cpp
// within one frame too
````

Before: `actions = reader.frame();`

## Line 230

````cpp
// half a second at 60 frames a second
````

Before: `const auto actions = reader.frame();`

## Line 235

````cpp
// what a long press beside the stick is timed from
````

Before: `CHECK(actions.press->position == Vec2{200, 100});`

## Line 253

````cpp
// half a second at 60 frames a second
````

Before: `const auto actions = reader.frame();`

## Line 256

````cpp
// the stick goes on moving
````

Before: `}`

## Line 272

````cpp
// the thumb lands mid-hold
````

Before: `CHECK_FALSE(hold.update(reader.frame().press, 0.1));`

## Line 275

````cpp
// and lifts
````

Before: `CHECK_FALSE(hold.update(reader.frame().press, 0.1));`

## Line 277

````cpp
// 0.4 s at rest
````

Before: `}`

## Line 289

````cpp
// a second free finger, there and gone in a frame
````

Before: `CHECK_FALSE(hold.update(reader.frame().press, 0.1));`

## Line 293

````cpp
// two more seconds at rest
````

Before: `fired += hold.update(reader.frame().press, 1.0 / 60) ? 1 : 0;`

## Line 336

````cpp
// alone since, but it shared the screen with 3
````

Before: `CHECK_FALSE(reader.frame().point.started);`

## Line 338

````cpp
// the same id again, alone: a tap
````

Before: `CHECK(reader.frame().point.started);`

## Line 376

````cpp
// the stick, after the free finger
````

Before: `auto actions = reader.frame();`

## Line 387

````cpp
// A script of one and two fingers in the middle of the window, where no control is: taps,
````

Before: `Reader reader;`

## Line 388

````cpp
// a drag, a pinch, thumbs taking turns. The controls add nothing and take nothing.
````

Before: `Reader reader;`

## Line 407

````cpp
// shared the screen: no tap
````

Before: `both([](SyntheticInput &d) { d.touch_down(3, {200, 150}); });`

## Line 414

````cpp
// met 5: no tap
````

Before: `CHECK(reader.controls.shown());`

## Line 427

````cpp
// 2, which shared the screen with 3, lifts, and the same id goes down again in that frame.
````

Before: `reader.device.touch_up(2).touch_down(2, {200, 60});`

## Line 437

````cpp
// Frames the application did not hand to the controls (a menu over the game, or controls
````

Before: `Reader reader;`

## Line 438

````cpp
// made while fingers rest on the screen): two fingers down together, one lifts. No
````

Before: `Reader reader;`

## Line 439

````cpp
// control holds either finger, so the one left read as read_actions() reads it: no tap.
````

Before: `Reader reader;`
