# Comments of include/kinetra/runtime/error_view.h

Raw material, not published: the comments removed from `include/kinetra/runtime/error_view.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// An error message in a panel over a screen that has no HUD lines to spare, such as a launch
````

Before: `#include <kinetra/view/input.h>`

## Line 3

````cpp
// menu: the text in the HUD error style (hud_text.h), as many lines as it needs up to the
````

Before: `#include <kinetra/view/input.h>`

## Line 4

````cpp
// whole window and scrolled with the wheel beyond that, and a close button like the
````

Before: `#include <kinetra/view/input.h>`

## Line 5

````cpp
// inspector's.
````

Before: `#include <kinetra/view/input.h>`

## Line 18

````cpp
/// What the error panel did with this frame's pointer.
````

Before: `struct ErrorPanelInput {`

## Line 20

````cpp
/// The pointer is over the panel. The caller keeps the pointer from what lies below.
````

Before: `bool captured{};`

## Line 22

````cpp
/// The close button was clicked. The caller removes the message.
````

Before: `bool close{};`

## Line 24

````cpp
/// The first line to show next: the caller's, moved by the wheel while the pointer is on
````

Before: `double first_line{};`

## Line 25

````cpp
/// the panel and kept within the message. Fractional, so a touchpad's small steps add up;
````

Before: `double first_line{};`

## Line 26

````cpp
/// the panel shows from its whole part. The caller keeps it until the message changes.
````

Before: `double first_line{};`

## Line 31

````cpp
/// The panel for `message` in a viewport of logical window pixels: as wide as the viewport
````

Before: `Aabb bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});`

## Line 32

````cpp
/// less the HUD margin on each side, and as high as its lines need, up to the viewport less
````

Before: `Aabb bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});`

## Line 33

````cpp
/// the margins. It sits at the bottom. When it would cover `keep_clear` there, such as a
````

Before: `Aabb bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});`

## Line 34

````cpp
/// menu's buttons, it sits directly above that region instead, a margin away, if the whole
````

Before: `Aabb bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});`

## Line 35

````cpp
/// message fits there; a longer message keeps the bottom and covers the region. A zero-sized
````

Before: `Aabb bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});`

## Line 36

````cpp
/// box at the bottom center for an empty message, or for a viewport too small for a title bar
````

Before: `Aabb bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});`

## Line 37

````cpp
/// and one line. Every function below takes the same `keep_clear`, so they agree on the panel.
````

Before: `Aabb bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});`

## Line 39

````cpp
/// The close button of the panel for `message`, at the right of its title bar; a zero-sized
````

Before: `Aabb close_bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});`

## Line 40

````cpp
/// box when the panel has none.
````

Before: `Aabb close_bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});`

## Line 42

````cpp
/// Every line of `message`, wrapped to the panel's width in the HUD error style. None for an
````

Before: `std::vector<std::string> lines(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});`

## Line 43

````cpp
/// empty message or a viewport the panel does not fit.
````

Before: `std::vector<std::string> lines(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});`

## Line 45

````cpp
/// How many of those lines the panel shows at once: all of them, or as many as the viewport
````

Before: `std::size_t visible_lines(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});`

## Line 46

````cpp
/// holds, when the wheel scrolls through the rest.
````

Before: `std::size_t visible_lines(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear = {});`

## Line 48

````cpp
/// Reads this frame's pointer against the panel for `message`, showing from `first_line`.
````

Before: `ErrorPanelInput update(const Input &input, std::string_view message, Vec2 viewport,`

## Line 51

````cpp
/// Draws the panel for `message` inside an active runtime frame, from the whole part of
````

Before: `void draw(Runtime &runtime, std::string_view message, Vec2 pointer, std::optional<Aabb> keep_clear = {},`

## Line 52

````cpp
/// `first_line` (kept within the message), with a scroll bar when not every line fits and the close button
````

Before: `void draw(Runtime &runtime, std::string_view message, Vec2 pointer, std::optional<Aabb> keep_clear = {},`

## Line 53

````cpp
/// lit while `pointer` (logical window pixels) is on it. Draws nothing for an empty message.
````

Before: `void draw(Runtime &runtime, std::string_view message, Vec2 pointer, std::optional<Aabb> keep_clear = {},`

## Line 56

````cpp
// namespace error_panel
````

Before: `}`

## Line 57

````cpp
// namespace kinetra
````
