# Comments of include/kinetra/runtime/detail/frame_loop.h

Raw material, not published: the comments removed from `include/kinetra/runtime/detail/frame_loop.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Internal to Kinetra's hosts (run_session, run_launcher): who calls the frames. No SDL and
````

Before: `#include <functional>`

## Line 3

````cpp
// no OpenGL; on the web the browser, through Emscripten.
````

Before: `#include <functional>`

## Line 8

````cpp
/// One frame of a host: polls, advances and draws once, then says whether to go on. `frames`
````

Before: `using FrameStep = std::function<bool(int &frames)>;`

## Line 9

````cpp
/// is the count of frames the host reports, which the step itself raises. The step owns
````

Before: `using FrameStep = std::function<bool(int &frames)>;`

## Line 10

````cpp
/// everything it needs between frames (on the heap), because on the web the browser calls it
````

Before: `using FrameStep = std::function<bool(int &frames)>;`

## Line 11

````cpp
/// after the function that started it was left.
````

Before: `using FrameStep = std::function<bool(int &frames)>;`

## Line 14

````cpp
/// Calls `step` once per frame, with a count that starts at 0, until it returns false.
````

Before: `int run_frames(FrameStep step);`

## Line 15

````cpp
/// On Linux and Windows a blocking loop that then destroys `step` and returns the count; an
````

Before: `int run_frames(FrameStep step);`

## Line 16

````cpp
/// exception from `step` leaves this function. In a browser (Emscripten) the browser calls
````

Before: `int run_frames(FrameStep step);`

## Line 17

````cpp
/// `step` once per animation frame (requestAnimationFrame) and this function never returns:
````

Before: `int run_frames(FrameStep step);`

## Line 18

````cpp
/// the code after it does not run, and the caller's `main` keeps its stack, so what `main`
````

Before: `int run_frames(FrameStep step);`

## Line 19

````cpp
/// made stays alive. When `step` returns false there, the browser stops calling it and `step`
````

Before: `int run_frames(FrameStep step);`

## Line 20

````cpp
/// is destroyed; the canvas keeps its last frame. An exception from `step` there is thrown
````

Before: `int run_frames(FrameStep step);`

## Line 21

````cpp
/// into the browser's frame callback, where no caller can catch it: it ends the page, which
````

Before: `int run_frames(FrameStep step);`

## Line 22

````cpp
/// shows the shell's error line. One loop at a time.
````

Before: `int run_frames(FrameStep step);`

## Line 24

````cpp
// namespace kinetra::detail
````
