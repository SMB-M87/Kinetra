#include <kinetra/runtime/detail/frame_loop.h>


#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

namespace kinetra::detail {
#ifdef __EMSCRIPTEN__
namespace {
/// The loop the browser runs. Static, so it outlives the stack of whoever started it.
struct BrowserLoop {
    FrameStep step;
    int frames = 0;
};
BrowserLoop &browser_loop() {
    static BrowserLoop loop;
    return loop;
}
void browser_frame() {
    BrowserLoop &loop = browser_loop();
    if (!loop.step(loop.frames)) {
        // Ends what the step owns (a session, a theme to restore) as the desktop does. First,
        // because a cancelled loop can end the program's runtime, after which nothing runs.
        loop.step = nullptr;
        emscripten_cancel_main_loop();
    }
}
} // namespace

int run_frames(FrameStep step) {
    BrowserLoop &loop = browser_loop();
    // A swap, not a move: std::function may copy a small target when it moves (libc++ does),
    // and on the web this argument is never destroyed, so a copy left in it would keep what
    // the step owns alive after the loop ends.
    loop.step.swap(step);
    loop.frames = 0;
    // 0 frames per second: requestAnimationFrame paces. `simulate_infinite_loop` leaves this
    // function by a JavaScript exception that keeps `main`'s stack, so it never returns.
    emscripten_set_main_loop(browser_frame, 0, true);
    return loop.frames; // not reached
}
#else
int run_frames(FrameStep step) {
    int frames = 0;
    while (step(frames)) {
    }
    return frames;
}
#endif
} // namespace kinetra::detail
