# Comments of tests/ui_cards_tests.cpp

Raw material, not published: the comments removed from `tests/ui_cards_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for the picture card and its overlay (include/kinetra/runtime/ui/cards.h):
````

Before: `#include <kinetra/runtime/ui/cards.h>`

## Line 2

````cpp
// their layout at several widths and window sizes, the summary's clipping, and the lit look
````

Before: `#include <kinetra/runtime/ui/cards.h>`

## Line 3

````cpp
// and presses under a synthetic pointer.
````

Before: `#include <kinetra/runtime/ui/cards.h>`

## Line 26

````cpp
/// Whether `inner` lies within `outer`, to a hundredth of a pixel.
````

Before: `bool within(ui::Rect inner, ui::Rect outer) {`

## Line 44

````cpp
// namespace
````

Before: `TEST_CASE("a picture card stacks a 16:9 picture, the name and two summary lines inside its height") {`

## Line 101

````cpp
// the focus lights it without the pointer
````

Before: `CHECK(event.lit);`
