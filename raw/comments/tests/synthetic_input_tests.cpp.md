# Comments of tests/synthetic_input_tests.cpp

Raw material, not published: the comments removed from `tests/synthetic_input_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Tests for kinetra::SyntheticInput (include/kinetra/view/synthetic_input.h): which frame
````

Before: `#include <kinetra/view/synthetic_input.h>`

## Line 2

````cpp
// reports each event, what stays between frames, and that the result is the Input the
````

Before: `#include <kinetra/view/synthetic_input.h>`

## Line 3

````cpp
// runtime fills for the same events. Header-only, so headless.
````

Before: `#include <kinetra/view/synthetic_input.h>`

## Line 20

````cpp
/// Whether `input` reports no event: no pressed key, no click, no wheel, no text, no lost focus.
````

Before: `bool no_events(const Input &input) {`

## Line 27

````cpp
/// Whether `input` has no key and no button down.
````

Before: `bool nothing_down(const Input &input) {`

## Line 32

````cpp
// namespace
````

Before: `TEST_CASE("a new device reports nothing") {`

## Line 265

````cpp
// touch is no mouse
````

Before: `CHECK(moved.mouse.x == 0);`

## Line 277

````cpp
// an id is free again once its finger left
````

Before: `const Input tap = device.next_frame();`

## Line 295

````cpp
// still down
````

Before: `CHECK_FALSE(overlapped(first, second));`
