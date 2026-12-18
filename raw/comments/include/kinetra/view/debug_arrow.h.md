# Comments of include/kinetra/view/debug_arrow.h

Raw material, not published: the comments removed from `include/kinetra/view/debug_arrow.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// The geometry of a debug arrow without a window: where its shaft and head lie in the
````

Before: `namespace kinetra {`

## Line 10

````cpp
/// world. An arrow is as long as the vector it shows and its strokes are world lengths, so it
````

Before: `namespace kinetra {`

## Line 11

````cpp
/// scales with the world as the bodies do: the picture is the same at every camera zoom.
````

Before: `namespace kinetra {`

## Line 12

````cpp
/// The runtime draws it (draw_debug_arrow in kinetra/runtime/debug_shapes.h), and an
````

Before: `namespace kinetra {`

## Line 13

````cpp
/// application draws the part of it within a body from the same numbers.
````

Before: `namespace kinetra {`

## Line 14

````cpp
///
````

Before: `namespace kinetra {`

## Line 15

````cpp
/// An application gives an arrow a meaning by its `reference`, the world length it draws
````

Before: `namespace kinetra {`

## Line 16

````cpp
/// for a value at its limit (arrow_vector): a velocity at top speed and a force at the
````

Before: `namespace kinetra {`

## Line 17

````cpp
/// largest acceleration are then one reference long, and half of either is half as long.
````

Before: `namespace kinetra {`

## Line 20

````cpp
/// How an arrow looks. `width` and `head` are fractions of the arrow's reference length, so
````

Before: `struct ArrowStyle {`

## Line 21

````cpp
/// one style gives arrows of the same proportions in every application's units. Every value
````

Before: `struct ArrowStyle {`

## Line 22

````cpp
/// must be finite and positive, and `head_angle` below a quarter turn.
````

Before: `struct ArrowStyle {`

## Line 24

````cpp
/// Shaft width; length of each side of the head from the tip; the head's angle to the
````

Before: `float width{0.04f}, head{0.14f}, head_angle{0.6f};`

## Line 25

````cpp
/// shaft in radians.
````

Before: `float width{0.04f}, head{0.14f}, head_angle{0.6f};`

## Line 27

````cpp
/// A filled triangle that the shaft ends at, or two lines from the tip, which the shaft
````

Before: `bool filled_head{};`

## Line 28

````cpp
/// runs through.
````

Before: `bool filled_head{};`

## Line 32

````cpp
/// A velocity: a thin shaft and a small filled head.
````

Before: `inline constexpr ArrowStyle velocity_arrow{`

## Line 35

````cpp
/// A force, one part of what changes a velocity: a wider shaft and a longer filled head, so
````

Before: `inline constexpr ArrowStyle force_arrow{`

## Line 36

````cpp
/// it never looks like a velocity.
````

Before: `inline constexpr ArrowStyle force_arrow{`

## Line 39

````cpp
/// The result of the forces, the change that is applied: the force style, wider, so it
````

Before: `inline constexpr ArrowStyle result_arrow{`

## Line 40

````cpp
/// stands out among its parts.
````

Before: `inline constexpr ArrowStyle result_arrow{`

## Line 44

````cpp
/// The vector to draw for `value` when a value as large as `limit` is `reference` world
````

Before: `inline Vec2 arrow_vector(Vec2 value, float limit, float reference) {`

## Line 45

````cpp
/// units long: `value * reference / limit`. A value above the limit gives a vector longer
````

Before: `inline Vec2 arrow_vector(Vec2 value, float limit, float reference) {`

## Line 46

````cpp
/// than the reference; a limit that is not positive gives zero, so nothing is drawn.
````

Before: `inline Vec2 arrow_vector(Vec2 value, float limit, float reference) {`

## Line 51

````cpp
/// An arrow in world coordinates. The shaft runs from `start` to `shaft_end`: the tip for
````

Before: `struct DebugArrow {`

## Line 52

````cpp
/// head lines, the middle of the head's base for a filled head. The head is the triangle
````

Before: `struct DebugArrow {`

## Line 53

````cpp
/// `tip`, `left`, `right`, `left` to the left of the arrow's direction; with head lines, the
````

Before: `struct DebugArrow {`

## Line 54

````cpp
/// lines from `tip` to `right` and `left`.
````

Before: `struct DebugArrow {`

## Line 55

````cpp
/// `width` is the shaft's width in world units.
````

Before: `struct DebugArrow {`

## Line 60

````cpp
/// Distance from start to tip, in world units.
````

Before: `float length() const { return kinetra::length(tip - start); }`

## Line 64

````cpp
/// The arrow from `position` to `position + vector`, in world units, or nothing for a zero
````

Before: `inline std::optional<DebugArrow> debug_arrow(Vec2 position, Vec2 vector, float reference,`

## Line 65

````cpp
/// vector. Its length is exactly |vector|: no arrow is stretched to a shortest length.
````

Before: `inline std::optional<DebugArrow> debug_arrow(Vec2 position, Vec2 vector, float reference,`

## Line 66

````cpp
///
````

Before: `inline std::optional<DebugArrow> debug_arrow(Vec2 position, Vec2 vector, float reference,`

## Line 67

````cpp
/// The strokes are the fractions of `style` times `reference`, the world length of a value
````

Before: `inline std::optional<DebugArrow> debug_arrow(Vec2 position, Vec2 vector, float reference,`

## Line 68

````cpp
/// at its limit (arrow_vector). An arrow shorter than twice its head's length is the whole
````

Before: `inline std::optional<DebugArrow> debug_arrow(Vec2 position, Vec2 vector, float reference,`

## Line 69

````cpp
/// arrow scaled down to its length, so the head never reaches past half of it.
````

Before: `inline std::optional<DebugArrow> debug_arrow(Vec2 position, Vec2 vector, float reference,`

## Line 70

````cpp
/// `pixels_per_unit`, the camera's zoom, changes one thing: a shaft thinner than one screen
````

Before: `inline std::optional<DebugArrow> debug_arrow(Vec2 position, Vec2 vector, float reference,`

## Line 71

````cpp
/// pixel is one pixel wide, because a thinner line is not drawn.
````

Before: `inline std::optional<DebugArrow> debug_arrow(Vec2 position, Vec2 vector, float reference,`

## Line 79

````cpp
// The share of the full size at which the head takes half of the arrow.
````

Before: `const float scale = std::min(1.f, magnitude / (2 * style.head * reference * along));`

## Line 92

````cpp
// namespace kinetra
````
