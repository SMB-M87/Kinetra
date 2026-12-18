#include <kinetra/runtime/detail/frame_loop.h>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

namespace kinetra::detail {
#ifdef __EMSCRIPTEN__
namespace {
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
        loop.step = nullptr;
        emscripten_cancel_main_loop();
    }
}
}

int run_frames(FrameStep step) {
    BrowserLoop &loop = browser_loop();
    loop.step.swap(step);
    loop.frames = 0;
    emscripten_set_main_loop(browser_frame, 0, true);
    return loop.frames;
}
#else
int run_frames(FrameStep step) {
    int frames = 0;
    while (step(frames)) {
    }
    return frames;
}
#endif
}
