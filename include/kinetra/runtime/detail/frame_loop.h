#pragma once
// Internal to Kinetra's hosts (run_session, run_launcher): who calls the frames. No SDL and
// no OpenGL; on the web the browser, through Emscripten.

#include <functional>

namespace kinetra::detail {
/// One frame of a host: polls, advances and draws once, then says whether to go on. `frames`
/// is the count of frames the host reports, which the step itself raises. The step owns
/// everything it needs between frames (on the heap), because on the web the browser calls it
/// after the function that started it was left.
using FrameStep = std::function<bool(int &frames)>;

/// Calls `step` once per frame, with a count that starts at 0, until it returns false.
/// On Linux and Windows a blocking loop that then destroys `step` and returns the count; an
/// exception from `step` leaves this function. In a browser (Emscripten) the browser calls
/// `step` once per animation frame (requestAnimationFrame) and this function never returns:
/// the code after it does not run, and the caller's `main` keeps its stack, so what `main`
/// made stays alive. When `step` returns false there, the browser stops calling it and `step`
/// is destroyed; the canvas keeps its last frame. An exception from `step` there is thrown
/// into the browser's frame callback, where no caller can catch it: it ends the page, which
/// shows the shell's error line. One loop at a time.
int run_frames(FrameStep step);
} // namespace kinetra::detail
