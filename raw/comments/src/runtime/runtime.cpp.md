# Comments of src/runtime/runtime.cpp

Raw material, not published: the comments removed from `src/runtime/runtime.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 22

````cpp
/// The pacer of a window that was just opened: asks the platform to wait for the display
````

Before: `detail::FramePacer opening_pacer(detail::Window &window, Log &log) {`

## Line 23

````cpp
/// when presenting, and says so in `log` when it does not.
````

Before: `detail::FramePacer opening_pacer(detail::Window &window, Log &log) {`

## Line 33

````cpp
// namespace
````

Before: `struct Runtime::Impl {`

## Line 36

````cpp
/// The log of a Runtime that was given none: warnings and errors on stderr. Before the
````

Before: `std::unique_ptr<Log> own_log;`

## Line 37

````cpp
/// window, which logs while it opens.
````

Before: `std::unique_ptr<Log> own_log;`

## Line 40

````cpp
/// First of the parts, so its OpenGL context outlives the renderer's objects.
````

Before: `detail::Window window;`

## Line 45

````cpp
/// After the window, so it is destroyed first: its device closes before the window's
````

Before: `Audio audio;`

## Line 46

````cpp
/// SDL_Quit().
````

Before: `Audio audio;`

## Line 48

````cpp
/// The viewport size that begin() set, in drawable pixels: what end() reads back.
````

Before: `int frame_width{}, frame_height{};`

## Line 50

````cpp
/// The drawable pixels of the rectangle that draw_into() draws in, from the bottom left;
````

Before: `struct Inset {`

## Line 51

````cpp
/// std::nullopt outside draw_into().
````

Before: `struct Inset {`

## Line 56

````cpp
/// Kinetra's actions of the last poll(), read from the window's input.
````

Before: `Actions<> actions;`

## Line 96

````cpp
// Escape alone closes: UiAction::back is a controller's B too, which goes back, not out.
````

Before: `return open && !(close_on_escape && impl_->window.input().hit(Key::escape));`

## Line 131

````cpp
// The window's frame: its drawable pixels per logical pixel, as begin() found them.
````

Before: `const float sx = float(impl_->frame_width) / camera.viewport.x;`

## Line 141

````cpp
// Restores the window's frame on every way out, an exception from `draw` too.
````

Before: `struct Restore {`

## Line 158

````cpp
// namespace kinetra
````
