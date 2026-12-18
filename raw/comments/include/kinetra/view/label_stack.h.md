# Comments of include/kinetra/view/label_stack.h

Raw material, not published: the comments removed from `include/kinetra/view/label_stack.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Where debug labels go on screen so that they do not cover each other, without a window.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// DebugLabels (kinetra/runtime/debug_shapes.h) draws them.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 15

````cpp
/// How a LabelStack places its labels, in logical screen pixels with y down. The defaults
````

Before: `struct LabelStackStyle {`

## Line 16

````cpp
/// are the sizes Kinetra-Lab's i4sim draws its name labels with.
````

Before: `struct LabelStackStyle {`

## Line 18

````cpp
/// From a label's anchor to the middle of its text's top edge: with the default the text
````

Before: `Vec2 offset{0, -16};`

## Line 19

````cpp
/// stands centered 16 pixels above the anchor.
````

Before: `Vec2 offset{0, -16};`

## Line 21

````cpp
/// How far a label moves up each time it overlaps a label placed before it; above 0.
````

Before: `float step = 14;`

## Line 23

````cpp
/// Space around a label's text that the text of no other label may enter: two labels are
````

Before: `float margin = 3;`

## Line 24

````cpp
/// apart when their text boxes, each grown by `margin` on every side, do not overlap.
````

Before: `float margin = 3;`

## Line 25

````cpp
/// Touching counts as overlap. Not negative.
````

Before: `float margin = 3;`

## Line 29

````cpp
/// Places labels above their anchors in screen space, each moved up until it is clear of the
````

Before: `class LabelStack {`

## Line 30

````cpp
/// labels placed before it, so the names of a dense row of bodies stay readable. The first
````

Before: `class LabelStack {`

## Line 31

````cpp
/// label stays where the style puts it; a later one moves up by `step` while it overlaps an
````

Before: `class LabelStack {`

## Line 32

````cpp
/// earlier one, at most once more than there are earlier labels, and then stays where it is
````

Before: `class LabelStack {`

## Line 33

````cpp
/// even if it still overlaps, so a frame never loops on a pathological scene. Placement
````

Before: `class LabelStack {`

## Line 34

````cpp
/// depends on the order of the calls and is exact: the same calls give the same bits.
````

Before: `class LabelStack {`

## Line 35

````cpp
///
````

Before: `class LabelStack {`

## Line 36

````cpp
/// Holds the boxes of the labels it placed; start a new stack, or clear() this one, for every
````

Before: `class LabelStack {`

## Line 37

````cpp
/// frame. Not thread-safe.
````

Before: `class LabelStack {`

## Line 40

````cpp
/// A stack that places labels by `style`. Throws std::invalid_argument for a nonfinite
````

Before: `explicit LabelStack(LabelStackStyle style = {}) : style_(style) {`

## Line 41

````cpp
/// offset, a step that is not finite and above zero, or a margin that is not finite and
````

Before: `explicit LabelStack(LabelStackStyle style = {}) : style_(style) {`

## Line 42

````cpp
/// at least zero.
````

Before: `explicit LabelStack(LabelStackStyle style = {}) : style_(style) {`

## Line 49

````cpp
/// Places a label whose text is `size` pixels wide and high for the screen point
````

Before: `Vec2 place(Vec2 anchor, Vec2 size) {`

## Line 50

````cpp
/// `anchor`, and returns the top-left corner of its text. The label is centered on the
````

Before: `Vec2 place(Vec2 anchor, Vec2 size) {`

## Line 51

````cpp
/// anchor's x at `style().offset` and moved up while it overlaps an earlier label (see
````

Before: `Vec2 place(Vec2 anchor, Vec2 size) {`

## Line 52

````cpp
/// the class). Throws std::invalid_argument for a nonfinite anchor or a size that is not
````

Before: `Vec2 place(Vec2 anchor, Vec2 size) {`

## Line 53

````cpp
/// finite and at least zero, placing nothing.
````

Before: `Vec2 place(Vec2 anchor, Vec2 size) {`

## Line 67

````cpp
/// The text box of every label placed so far, grown by the margin, in the order placed.
````

Before: `std::span<const Aabb> placed() const { return placed_; }`

## Line 69

````cpp
/// Forgets every label placed, keeping the style.
````

Before: `void clear() { placed_.clear(); }`

## Line 74

````cpp
/// The text box of a label at `label` with `size`, grown by the margin. Written as
````

Before: `Aabb bounds(Vec2 label, Vec2 size) const {`

## Line 75

````cpp
/// `label + (size + margin)` so that the bits match the sums i4sim computed by hand.
````

Before: `Aabb bounds(Vec2 label, Vec2 size) const {`

## Line 91

````cpp
// namespace kinetra
````
