# Comments of tests/action_tests.cpp

Raw material, not published: the comments removed from `tests/action_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Tests for the action layer (include/kinetra/view/actions.h): buttons with their edges over
````

Before: `#include <kinetra/view/actions.h>`

## Line 2

````cpp
// frames, chords, directions, the pointer, pan and zoom, the last device, the overlay
````

Before: `#include <kinetra/view/actions.h>`

## Line 3

````cpp
// actions on today's keys, and touch: taps, drags and pinches (view/gestures.h). Every frame
````

Before: `#include <kinetra/view/actions.h>`

## Line 4

````cpp
// comes from a SyntheticInput. Header-only, so headless.
````

Before: `#include <kinetra/view/actions.h>`

## Line 27

````cpp
/// An application's own actions, as an application declares them.
````

Before: `enum class Play { fire, jump, count };`

## Line 30

````cpp
/// The bindings of Play: fire on F or the left button, jump on Space.
````

Before: `Bindings<Play> play_bindings() {`

## Line 38

````cpp
/// Reads one frame after another from one device, keeping the previous frame's actions.
````

Before: `template <typename A = kinetra::NoAction> struct Reader {`

## Line 48

````cpp
// namespace
````

Before: `TEST_CASE("a button starts in its first frame and is held until released") {`

## Line 164

````cpp
// the drag starts here: no movement before it counts
````

Before: `CHECK(start.pan.y == 0);`

## Line 170

````cpp
// held, not moved
````

Before: `reader.device.release_button(MouseButton::right).move_to({200, 200});`

## Line 189

````cpp
// no event: kept
````

Before: `reader.device.move_to({5, 5});`

## Line 197

````cpp
// both: the keyboard
````

Before: `}`

## Line 232

````cpp
// debug_menu is the chord above
````

Before: `for (std::size_t k = 0; k < static_cast<std::size_t>(Key::count); ++k) {`

## Line 280

````cpp
// a press waits: the finger may still drag
````

Before: `CHECK_FALSE(down.point.held);`

## Line 282

````cpp
// where the finger is
````

Before: `CHECK(down.mouse.x == 5);`

## Line 283

````cpp
// the mouse stays
````

Before: `CHECK(down.device == Device::touch);`

## Line 285

````cpp
// within the slop
````

Before: `const auto tap = reader.frame();`

## Line 291

````cpp
// no drag
````

Before: `const auto after = reader.frame();`

## Line 294

````cpp
// back to the mouse
````

Before: `CHECK(after.device == Device::touch);`

## Line 295

````cpp
// no event: kept
````

Before: `}`

## Line 313

````cpp
// within the slop: not yet a drag
````

Before: `CHECK(within.pan.x == 0);`

## Line 321

````cpp
// held, not moved
````

Before: `CHECK(still.pan.x == 0);`

## Line 323

````cpp
// back near the start
````

Before: `const auto up = reader.frame();`

## Line 325

````cpp
// it dragged: no tap
````

Before: `CHECK_FALSE(up.panning);`

## Line 337

````cpp
// 40 apart to 120 apart: two steps of 40
````

Before: `const auto spread = reader.frame();`

## Line 341

````cpp
// 120 to 60 apart
````

Before: `CHECK(reader.frame().zoom == doctest::Approx(-1.5));`

## Line 345

````cpp
// both up at once: no tap
````

Before: `}`

## Line 356

````cpp
// a new finger alone taps again
````

Before: `CHECK(reader.frame().point.started);`

## Line 373

````cpp
// In the other order they met: neither is a tap.
````

Before: `reader.device.touch_down(3, {50, 50});`

## Line 388

````cpp
// within the slop
````

Before: `const auto still = reader.frame();`

## Line 393

````cpp
// past it: a drag from then on
````

Before: `CHECK_FALSE(reader.frame().press);`

## Line 403

````cpp
// a new touch, though at the same place
````

Before: `reader.device.touch_down(3, {200, 50});`

## Line 407

````cpp
// finger 2 shared the screen: no tap, no press
````

Before: `reader.device.touch_up(2);`

## Line 411

````cpp
// a tap within one frame is a tap, never a press
````

Before: `}`

## Line 443

````cpp
// The pointer left the mouse's position for the tap and came back: no mouse move.
````

Before: `CHECK(reader.frame().device == Device::touch);`

## Line 473

````cpp
// lifted: a tap, no press
````

Before: `reader.device.touch_down(1, {50, 50});`

## Line 474

````cpp
// the same id at the same place is another finger
````

Before: `const auto again = reader.frame().press;`

## Line 492

````cpp
// within the slop
````

Before: `CHECK_FALSE(step());`

## Line 505

````cpp
// the tap a caller drops
````

Before: `CHECK_FALSE(hold.pressed());`

## Line 555

````cpp
// the same id, a new touch
````

Before: `CHECK_FALSE(step());`

## Line 604

````cpp
// one frame: up, then down
````

Before: `CHECK_FALSE(step(0.1));`

## Line 607

````cpp
// the lift's tap, which the caller drops
````

Before: `CHECK_FALSE(hold.pressed());`

## Line 621

````cpp
// 0.4 s in all for the old touch, none for the new one
````

Before: `CHECK_FALSE(hold.released());`
