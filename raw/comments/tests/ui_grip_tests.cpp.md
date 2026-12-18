# Comments of tests/ui_grip_tests.cpp

Raw material, not published: the comments removed from `tests/ui_grip_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for the UI kit's grip and title-row buttons
````

Before: `#include <kinetra/runtime/ui/grip.h>`

## Line 2

````cpp
// (include/kinetra/runtime/ui/grip.h): a Frame without a Runtime draws nothing but answers
````

Before: `#include <kinetra/runtime/ui/grip.h>`

## Line 3

````cpp
// input, so each case drives a grip with a SyntheticInput, one Frame per frame, as a player
````

Before: `#include <kinetra/runtime/ui/grip.h>`

## Line 4

````cpp
// moving a HUD element in play would (SMB-M87/Kinetra-Lab#943, T8).
````

Before: `#include <kinetra/runtime/ui/grip.h>`

## Line 27

````cpp
/// A device, the frame state and one grip's state: what an application keeps.
````

Before: `struct Screen {`

## Line 37

````cpp
/// One frame: the grip of the element at `place`, which follows the drag as a caller's would.
````

Before: `ui::GripDrag frame() {`

## Line 46

````cpp
/// The grip's rectangle for the element where it is now.
````

Before: `ui::Rect grip() const {`

## Line 62

````cpp
// namespace
````

Before: `TEST_CASE("a grip sits left of its element at the row height, or inside it at the window's edge") {`

## Line 84

````cpp
// the press itself moves nothing
````

Before: `screen.device.move_to(Vec2{400, 300} + grab);`

## Line 135

````cpp
// below a toolbar
````

Before: `const Vec2 press = screen.grip().center();`

## Line 197

````cpp
// moved in its last frame
````

Before: `drag = screen.frame();`

## Line 250

````cpp
// The panel's map under the buttons, called after them.
````

Before: `pressed.map = ui::button(frame, panel, "", "test.map");`

## Line 279

````cpp
// Cases from the tester session (SMB-M87/Kinetra#419): edges of the contract in grip.h.
````

Before: `TEST_CASE("a grip goes inside its element exactly when the area leaves less than its side on the left") {`

## Line 286

````cpp
// just room: left of the element
````

Before: `screen.place = {{100 + side - 1, 50}, {100, 80}};`

## Line 288

````cpp
// one pixel short: inside
````

Before: `}`

## Line 384

````cpp
// Drag the map's grip right over the bars' grip and beyond.
````

Before: `device.move_to({500 - side / 2, 400 + side / 2});`

## Line 409

````cpp
// an overlay's place of last frame, over the grip
````

Before: `const ui::GripDrag drag = ui::grip(frame, grip_state, place, grip_area, "test.grip");`
