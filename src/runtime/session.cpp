#include <chrono>
#include <kinetra/runtime/detail/frame_loop.h>
#include <kinetra/runtime/session.h>
#include <stdexcept>

namespace kinetra {
int run_session(Runtime &runtime, Session &session, int frame_limit) {
    if (frame_limit < 0)
        throw std::invalid_argument("Negative frame limit");
    using Clock = std::chrono::steady_clock;
    // `previous` lives in the step, which run_frames() keeps: a browser calls the step after
    // this function was left.
    return detail::run_frames(
        [&runtime, &session, frame_limit, previous = Clock::now()](int &frames) mutable {
            if (!runtime.poll(session.close_on_escape()))
                return false;
            const auto now = Clock::now();
            session.advance(std::chrono::duration<double>(now - previous).count(), runtime.input(),
                            runtime.camera);
            // A menu has no meaning without a launcher, so every request ends the run.
            if (session.request() != SessionRequest::none)
                return false;
            previous = now;
            session.render(runtime);
            runtime.title(session.title());
            return ++frames != frame_limit;
        });
}
} // namespace kinetra
