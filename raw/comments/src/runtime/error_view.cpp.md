# Comments of src/runtime/error_view.cpp

Raw material, not published: the comments removed from `src/runtime/error_view.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
// The title bar, close button and scroll bar match the inspector's, so the two panels read
````

Before: `constexpr float title_height = 24;`

## Line 15

````cpp
// as one kind.
````

Before: `constexpr float title_height = 24;`

## Line 20

````cpp
// The narrowest text area a message is shown in, in screen pixels: a few characters.
````

Before: `constexpr float min_text_width = 24 * hud::text_scale;`

## Line 22

````cpp
// One wheel notch moves one line: an error has few lines, each worth reading.
````

Before: `constexpr double lines_per_notch = 1;`

## Line 27

````cpp
// Every line of the message; the panel shows `visible` of them at a time.
````

Before: `std::vector<std::string> lines;`

## Line 49

````cpp
// Whole pixels, so input and painting agree on every edge.
````

Before: `const float width = std::floor(viewport.x - 2 * hud::margin);`

## Line 66

````cpp
// The panel leaves `keep_clear` free when it can: at the window's bottom if it misses the
````

Before: `if (keep_clear && overlaps(box(window_bottom, wrapped.size()), *keep_clear)) {`

## Line 67

````cpp
// region there, else directly above it if the whole message fits; only a longer message
````

Before: `if (keep_clear && overlaps(box(window_bottom, wrapped.size()), *keep_clear)) {`

## Line 68

````cpp
// covers it, since the panel then needs the window's height.
````

Before: `if (keep_clear && overlaps(box(window_bottom, wrapped.size()), *keep_clear)) {`

## Line 84

````cpp
// namespace
````

Before: `Aabb bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear) {`

## Line 108

````cpp
// A positive wheel scrolls away from the user, toward the message's start.
````

Before: `const double start = std::isfinite(first_line) ? first_line : 0.0;`

## Line 109

````cpp
// Fractions add up, as in the inspector: a touchpad sends small steps every frame.
````

Before: `const double start = std::isfinite(first_line) ? first_line : 0.0;`

## Line 130

````cpp
// Each line is centered in its HUD line height, as on the HUD.
````

Before: `const float inset = (hud::line_height - 7 * hud::text_scale) / 2;`

## Line 138

````cpp
// The inspector's scroll bar: a thin thumb whose length and place show the window.
````

Before: `const float track = size.y - title_height - padding;`

## Line 149

````cpp
// namespace kinetra::error_panel
````
