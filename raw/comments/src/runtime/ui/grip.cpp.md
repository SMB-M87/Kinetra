# Comments of src/runtime/ui/grip.cpp

Raw material, not published: the comments removed from `src/runtime/ui/grip.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// The grip's sign: two columns of three dots, in the bitmap font's 5 × 7 layout.
````

Before: `constexpr IconBitmap grip_sign{0b00000, 0b01010, 0b00000, 0b01010, 0b00000, 0b01010, 0b00000};`

## Line 18

````cpp
/// The side of a grip and of a title-row button in screen pixels: the theme's row height.
````

Before: `float square(const Frame &frame) {`

## Line 23

````cpp
/// `rect` dragged by the pointer at `pointer`, grabbed at `grab`, snapped and kept inside.
````

Before: `Rect dragged_to(const Frame &frame, Rect rect, Vec2 pointer, Vec2 grab, const GripArea &area) {`

## Line 42

````cpp
// namespace
````

Before: `Rect grip_rect(const Frame &frame, Rect element, Rect area) {`

## Line 63

````cpp
// A finger's drag lasts while that finger is down; the mouse's while the Frame keeps the
````

Before: `const Finger *finger = state.finger ? finger_named(*state.finger) : nullptr;`

## Line 64

````cpp
// grip active, which it lets go when the button goes up or a new press begins.
````

Before: `const Finger *finger = state.finger ? finger_named(*state.finger) : nullptr;`

## Line 67

````cpp
// The release frame still moves the element to where the finger or the mouse went up,
````

Before: `if (state.finger ? finger != nullptr : held || !point.started)`

## Line 68

````cpp
// unless a new press began there, which says nothing of where this drag ended.
````

Before: `if (state.finger ? finger != nullptr : held || !point.started)`

## Line 99

````cpp
// A tap within one frame is taken, and moves nothing.
````

Before: `state.dragging = finger.down;`

## Line 122

````cpp
// namespace kinetra::ui
````
