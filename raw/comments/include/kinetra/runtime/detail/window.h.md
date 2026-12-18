# Comments of include/kinetra/runtime/detail/window.h

Raw material, not published: the comments removed from `include/kinetra/runtime/detail/window.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Internal to Kinetra::Runtime: the SDL window with its OpenGL context and its input. The
````

Before: `#include <array>`

## Line 3

````cpp
// header names no SDL or OpenGL type besides the opaque window, so it compiles without them.
````

Before: `#include <array>`

## Line 19

````cpp
/// A size in whole pixels.
````

Before: `struct PixelSize {`

## Line 24

````cpp
/// The window of one Runtime: SDL's video subsystem, the window with its icon and title, the
````

Before: `class Window {`

## Line 25

````cpp
/// OpenGL 3.3 core context (ES 3.0 in a KINETRA_GLES3 build), the window's events as an
````

Before: `class Window {`

## Line 26

````cpp
/// Input, and presenting. Own on the main thread; only one may exist at a time. The context
````

Before: `class Window {`

## Line 27

````cpp
/// is current from construction to destruction, so whatever draws with it is destroyed first.
````

Before: `class Window {`

## Line 30

````cpp
/// Opens a resizable window of `width` x `height` logical pixels with the Kinetra icon
````

Before: `Window(const std::string &title, int width, int height, Log &log);`

## Line 31

````cpp
/// and makes its OpenGL context current, as Runtime's constructor promises. Throws
````

Before: `Window(const std::string &title, int width, int height, Log &log);`

## Line 32

````cpp
/// std::runtime_error when another Window exists, before it checks anything else;
````

Before: `Window(const std::string &title, int width, int height, Log &log);`

## Line 33

````cpp
/// std::invalid_argument for nonpositive dimensions; and std::runtime_error when SDL or
````

Before: `Window(const std::string &title, int width, int height, Log &log);`

## Line 34

````cpp
/// the context fails, or when the context is older than the one asked for. Leaves nothing
````

Before: `Window(const std::string &title, int width, int height, Log &log);`

## Line 35

````cpp
/// open when it throws. Writes what it does without, such as a missing icon, to `log`,
````

Before: `Window(const std::string &title, int width, int height, Log &log);`

## Line 36

````cpp
/// which it borrows only during construction.
````

Before: `Window(const std::string &title, int width, int height, Log &log);`

## Line 38

````cpp
/// Destroys the context and the window, shuts SDL down and allows a new Window.
````

Before: `~Window();`

## Line 43

````cpp
/// Processes the pending window events into input(), and the pointer's position. Returns
````

Before: `bool poll();`

## Line 44

````cpp
/// false once the window was closed.
````

Before: `bool poll();`

## Line 46

````cpp
/// Input of the last poll(); the reference stays valid for the Window's lifetime.
````

Before: `const Input &input() const { return input_; }`

## Line 48

````cpp
/// Sets the window title; repeating the current title makes no SDL call.
````

Before: `void title(const std::string &text);`

## Line 50

````cpp
/// The window's size in logical pixels, as SDL reports it.
````

Before: `PixelSize size() const;`

## Line 52

````cpp
/// The size of what OpenGL draws into, in drawable pixels: larger than size() with
````

Before: `PixelSize drawable_size() const;`

## Line 53

````cpp
/// display scaling.
````

Before: `PixelSize drawable_size() const;`

## Line 55

````cpp
/// Presents the drawn frame: swaps the window's buffers.
````

Before: `void present();`

## Line 57

````cpp
/// Asks the platform to wait for the display when presenting (true), or to stop waiting
````

Before: `bool wait_for_display(bool wait);`

## Line 58

````cpp
/// (false), and returns whether presenting now waits. A platform that refuses to stop
````

Before: `bool wait_for_display(bool wait);`

## Line 59

````cpp
/// keeps waiting. In a browser presenting always waits: requestAnimationFrame paces.
````

Before: `bool wait_for_display(bool wait);`

## Line 61

````cpp
/// Seconds between refreshes of the display that shows the window now; 1/60 when SDL
````

Before: `double refresh_interval() const;`

## Line 62

````cpp
/// does not know the display's rate.
````

Before: `double refresh_interval() const;`

## Line 70

````cpp
/// The OpenGL context, an SDL_GLContext.
````

Before: `void *context_{};`

## Line 73

````cpp
/// One game controller, by SDL's instance id: the pad_ keys (A, B, up, down, left, right, in
````

Before: `struct Controller {`

## Line 74

````cpp
/// Key's order) its buttons hold, and the directions its left stick holds. Input holds a pad_
````

Before: `struct Controller {`

## Line 75

````cpp
/// key while any controller does.
````

Before: `struct Controller {`

## Line 82

````cpp
/// The controller with `id`, added when it is not known yet.
````

Before: `Controller &controller(std::int32_t id);`

## Line 87

````cpp
// namespace kinetra::detail
````
