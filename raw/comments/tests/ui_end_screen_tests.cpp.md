# Comments of tests/ui_end_screen_tests.cpp

Raw material, not published: the comments removed from `tests/ui_end_screen_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for the end screen (include/kinetra/runtime/ui/end_screen.h,
````

Before: `#include <kinetra/runtime/ui/end_screen.h>`

## Line 2

````cpp
// SMB-M87/Kinetra-Lab#476, T8): its layout fits the area at a desktop and a phone size, and its
````

Before: `#include <kinetra/runtime/ui/end_screen.h>`

## Line 3

````cpp
// action is taken by a fresh press once the lock is over, never during it.
````

Before: `#include <kinetra/runtime/ui/end_screen.h>`

## Line 35

````cpp
/// A screen with every kind of section, as a game's round over or a simulation's report fills it.
````

Before: `ui::EndScreen full_screen() {`

## Line 71

````cpp
// The badge sits on the title row, right of the title.
````

Before: `CHECK(layout.badge.top() >= layout.title.top() - 0.01f);`

## Line 77

````cpp
// Centered.
````

Before: `CHECK(layout.card.center().x == doctest::Approx(area.center().x));`

## Line 82

````cpp
// namespace
````

Before: `TEST_CASE("the end screen's parts lie inside the area at a desktop and a phone size") {`

## Line 148

````cpp
// During the lock: neither a click on the button nor a key takes it.
````

Before: `screen.device.move_to(action.center()).click();`

## Line 162

````cpp
// Nothing pressed: nothing taken.
````

Before: `CHECK(taken == 0);`

## Line 177

````cpp
// Keys and the button held from before the screen, through the lock: never taken.
````

Before: `screen.device.press(Key::space).press(Key::enter).move_to({10, 10}).press_button(MouseButton::left);`

## Line 202

````cpp
// Still held: not again.
````

Before: `CHECK(taken == 1);`

## Line 254

````cpp
// Tester's cases (SMB-M87/Kinetra#418): the keys and pointers the end screen must leave alone,
````

Before: `namespace {`

## Line 255

````cpp
// presses that began during the lock, and the card's width, columns and order of parts.
````

Before: `namespace {`

## Line 258

````cpp
/// A screen past its lock, and how often the action was taken.
````

Before: `struct Unlocked {`

## Line 271

````cpp
// namespace
````

Before: `TEST_CASE("the end screen leaves Escape and other keys to the caller and takes a controller's A") {`

## Line 333

````cpp
// Went down in the lock.
````

Before: `state.advance(0.3);`

## Line 337

````cpp
// Still held after it.
````

Before: `CHECK(taken == 0);`

## Line 342

````cpp
// D8: an input already down when the lock ends counts only when pressed again. A tap is read
````

Before: `const ui::EndScreen end = full_screen();`

## Line 343

````cpp
// when the finger lifts, so a finger that touched during the lock must not count as a tap
````

Before: `const ui::EndScreen end = full_screen();`

## Line 344

````cpp
// once the lock is over; a new tap after it does.
````

Before: `const ui::EndScreen end = full_screen();`

## Line 427

````cpp
// The action is centered in the card.
````

Before: `CHECK(layout.action.center().x == doctest::Approx(layout.card.center().x));`

## Line 434

````cpp
// The header: the card is "never larger than area", parts that do not fit are clipped away,
````

Before: `const ui::EndScreen end = full_screen();`

## Line 435

````cpp
// "the action always kept". An area only a little taller than the action and its hint still
````

Before: `const ui::EndScreen end = full_screen();`

## Line 436

````cpp
// holds both, at a desktop's scale and at a phone's.
````

Before: `const ui::EndScreen end = full_screen();`

## Line 459

````cpp
// The contract for the caller's widgets under `area`: the end screen holds a press in its
````

Before: `const ui::EndScreen end = full_screen();`

## Line 460

````cpp
// area against the widgets called after it, so a dimmed HUD button does not act on the run.
````

Before: `const ui::EndScreen end = full_screen();`

## Line 476

````cpp
// During the lock as well: the press is the screen's, and does nothing.
````

Before: `ui::EndScreenState locked;`
