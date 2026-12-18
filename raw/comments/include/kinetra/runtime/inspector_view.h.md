# Comments of include/kinetra/runtime/inspector_view.h

Raw material, not published: the comments removed from `include/kinetra/runtime/inspector_view.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// What the read-only inspector did with this frame's pointer.
````

Before: `struct InspectorInput {`

## Line 15

````cpp
/// The pointer is over the panel. The caller suppresses world pointer actions.
````

Before: `bool captured{};`

## Line 17

````cpp
/// The close button was clicked. The caller clears the selection.
````

Before: `bool close{};`

## Line 19

````cpp
/// The check LOCKED was clicked, which shows only for a snapshot with a lock. The caller
````

Before: `bool toggle_lock{};`

## Line 20

````cpp
/// turns its lock over.
````

Before: `bool toggle_lock{};`

## Line 24

````cpp
/// Scrollable inspector anchored at the top right of a caller-provided area, with a close button
````

Before: `struct InspectorCards {`

## Line 25

````cpp
/// and, for a snapshot with a lock, a check LOCKED in its title bar. All geometry uses logical
````

Before: `struct InspectorCards {`

## Line 26

````cpp
/// window pixels. The application owns the selection and the snapshot.
````

Before: `struct InspectorCards {`

## Line 27

````cpp
/// The explain cards of the inspector's parts, by id (kinetra/view/ui/explain.h); an empty id
````

Before: `struct InspectorCards {`

## Line 28

````cpp
/// is a part without a card.
````

Before: `struct InspectorCards {`

## Line 30

````cpp
/// The panel, its close button and its LOCKED check.
````

Before: `std::string panel{}, close{}, lock{};`

## Line 36

````cpp
/// The rectangle used for drawing and pointer capture, or a zero-sized box if the
````

Before: `Aabb bounds(const InspectorSnapshot &snapshot, Aabb area) const;`

## Line 37

````cpp
/// available area cannot fit a title bar and a row.
````

Before: `Aabb bounds(const InspectorSnapshot &snapshot, Aabb area) const;`

## Line 39

````cpp
/// Consume the pointer inside the panel and scroll on wheel input.
````

Before: `InspectorInput update(const Input &input, const InspectorSnapshot &snapshot, Aabb area);`

## Line 41

````cpp
/// Draw the snapshot inside an active runtime frame, using the same area as update, in
````

Before: `void draw(Runtime &runtime, const InspectorSnapshot &snapshot, Aabb area) const;`

## Line 42

````cpp
/// ui::overlay_theme() (runtime/ui/draw.h).
````

Before: `void draw(Runtime &runtime, const InspectorSnapshot &snapshot, Aabb area) const;`

## Line 44

````cpp
/// Draws as draw() above does, in `theme`.
````

Before: `void draw(Runtime &runtime, const InspectorSnapshot &snapshot, Aabb area, const ui::Theme &theme) const;`

## Line 46

````cpp
/// Registers with `frame`, for explain mode, what draw() shows for the same snapshot and
````

Before: `void explain(ui::Frame &frame, const InspectorSnapshot &snapshot, Aabb area,`

## Line 47

````cpp
/// area: the panel, its close button and, when the snapshot has one, its LOCKED check, with
````

Before: `void explain(ui::Frame &frame, const InspectorSnapshot &snapshot, Aabb area,`

## Line 48

````cpp
/// their ids from `cards`. Registers nothing when the panel does not fit.
````

Before: `void explain(ui::Frame &frame, const InspectorSnapshot &snapshot, Aabb area,`

## Line 51

````cpp
/// Return to the first row when the application changes or clears its selection.
````

Before: `void reset();`

## Line 58

````cpp
// namespace kinetra
````
