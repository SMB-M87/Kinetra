# Comments of tests/label_stack_tests.cpp

Raw material, not published: the comments removed from `tests/label_stack_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::LabelStack (include/kinetra/view/label_stack.h). Every scene runs
````

Before: `#include <kinetra/view/label_stack.h>`

## Line 2

````cpp
// in two frames: the screen as it is, and one at four times the size moved by (-2048.5,
````

Before: `#include <kinetra/view/label_stack.h>`

## Line 3

````cpp
// 1024.25), with the style scaled alike. The values are dyadic, so both frames are exact.
````

Before: `#include <kinetra/view/label_stack.h>`

## Line 18

````cpp
/// A screen at `scale` times the size, moved by `shift`.
````

Before: `struct Frame {`

## Line 31

````cpp
/// The size of a two-character label in i4sim: six pixels per character, seven high.
````

Before: `constexpr Vec2 text{12, 7};`

## Line 40

````cpp
// namespace
````

Before: `TEST_CASE("a first label stands centered above its anchor at the style's offset") {`

## Line 71

````cpp
// The second label lands just above the first; the third collides with the first and,
````

Before: `stack.place(frame.point({100, 200}), frame.size(text));`

## Line 72

````cpp
// one step up, with the second.
````

Before: `stack.place(frame.point({100, 200}), frame.size(text));`

## Line 83

````cpp
// box from x 91 to 109
````

Before: `CHECK(same(stack.place(frame.point({118, 200}), frame.size(text)), frame.point({112, 170})));`

## Line 84

````cpp
// A second box from x 109 touches the first and moves; one from 109.25 stays.
````

Before: `CHECK(same(stack.place(frame.point({118, 200}), frame.size(text)), frame.point({112, 170})));`

## Line 96

````cpp
// Text boxes from x 94 to 106 and from 108 to 120: two pixels apart.
````

Before: `LabelStack wide(frame.style());`

## Line 115

````cpp
// A tall earlier label covers everything two steps can reach.
````

Before: `stack.place(frame.point({100, 100}), frame.size({30, 200}));`

## Line 120

````cpp
// With a short earlier label, the same first step clears it.
````

Before: `LabelStack short_label(frame.style());`
