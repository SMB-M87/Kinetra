# Comments of src/runtime/frame_loop.cpp

Raw material, not published: the comments removed from `src/runtime/frame_loop.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// The loop the browser runs. Static, so it outlives the stack of whoever started it.
````

Before: `struct BrowserLoop {`

## Line 22

````cpp
// Ends what the step owns (a session, a theme to restore) as the desktop does. First,
````

Before: `loop.step = nullptr;`

## Line 23

````cpp
// because a cancelled loop can end the program's runtime, after which nothing runs.
````

Before: `loop.step = nullptr;`

## Line 28

````cpp
// namespace
````

Before: `int run_frames(FrameStep step) {`

## Line 32

````cpp
// A swap, not a move: std::function may copy a small target when it moves (libc++ does),
````

Before: `loop.step.swap(step);`

## Line 33

````cpp
// and on the web this argument is never destroyed, so a copy left in it would keep what
````

Before: `loop.step.swap(step);`

## Line 34

````cpp
// the step owns alive after the loop ends.
````

Before: `loop.step.swap(step);`

## Line 37

````cpp
// 0 frames per second: requestAnimationFrame paces. `simulate_infinite_loop` leaves this
````

Before: `emscripten_set_main_loop(browser_frame, 0, true);`

## Line 38

````cpp
// function by a JavaScript exception that keeps `main`'s stack, so it never returns.
````

Before: `emscripten_set_main_loop(browser_frame, 0, true);`

## Line 40

````cpp
// not reached
````

Before: `}`

## Line 50

````cpp
// namespace kinetra::detail
````
