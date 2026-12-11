// The browser smoke test of the web build (tools/web_smoke.mjs runs it in headless Chromium).
// The Runtime lives on main's stack, as in an application: on the web run_session() and
// run_launcher() never return, and the browser calls each frame after main was left.
// The page passes `--launcher` to run through run_launcher() instead of run_session().
#include <kinetra/runtime/audio.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/launcher.h>
#include <kinetra/runtime/session.h>
#include <kinetra/runtime/sound.h>

#include <cstdio>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {
using namespace kinetra;

constexpr int checked_frame = 3;
constexpr Color background{0.2f, 0.6f, 0.9f, 1};

/// Clears every frame to `background`, checks one read-back pixel in frame `checked_frame`,
/// prints the outcome, and asks to exit.
class SmokeSession final : public Session {
  public:
    explicit SmokeSession(std::string mode) : mode_(std::move(mode)) {}
    ~SmokeSession() override { std::printf("kinetra-web-smoke: %s session destroyed\n", mode_.c_str()); }

    void advance(double elapsed, const Input &, Camera2D &) override {
        if (elapsed < 0)
            fail("negative frame time");
        // The frame whose request() ends the loop: the host draws it no more.
        if (done_ && !exit_seen_) {
            exit_seen_ = true;
            std::printf("kinetra-web-smoke: %s asks to exit\n", mode_.c_str());
        }
    }
    void render(Runtime &runtime) override {
        // Before any gesture, as a game's first sound: the page resumes the browser's
        // suspended AudioContext on the first tap or key (tools/web_smoke.mjs checks it).
        if (frames_ == 0)
            runtime.audio().play(sounds::click());
        if (done_)
            fail("drawn after asking to exit");
        runtime.reader().read_back(true);
        runtime.begin(background);
        runtime.end();
        if (++frames_ != checked_frame)
            return;
        const FramePixels &frame = runtime.reader().frame();
        const auto pixel = frame.pixel(frame.width / 2, frame.height / 2);
        // 0.2, 0.6 and 0.9 of 255, with one step of rounding either way.
        const auto near = [](int value, int expected) {
            return value >= expected - 1 && value <= expected + 1;
        };
        if (near(pixel[0], 51) && near(pixel[1], 153) && near(pixel[2], 230))
            std::printf("kinetra-web-smoke: ok %s %dx%d, audio %s\n", mode_.c_str(), frame.width,
                        frame.height, runtime.audio().available() ? "open" : runtime.audio().error().c_str());
        else
            fail("pixel " + std::to_string(pixel[0]) + " " + std::to_string(pixel[1]) + " " +
                 std::to_string(pixel[2]));
        done_ = true;
    }
    std::string title() override { return "Kinetra web smoke"; }
    SessionRequest request() const override { return done_ ? SessionRequest::exit : SessionRequest::none; }

  private:
    void fail(const std::string &why) {
        std::printf("kinetra-web-smoke: FAIL %s %s\n", mode_.c_str(), why.c_str());
        done_ = true;
    }
    std::string mode_;
    int frames_ = 0;
    bool done_ = false;
    bool exit_seen_ = false;
};
} // namespace

int main(int argc, char **argv) {
    const bool launcher = argc > 1 && std::string_view(argv[1]) == "--launcher";
    Runtime runtime("Kinetra web smoke", 320, 240);
    int frames = 0;
    if (launcher) {
        std::vector<ApplicationRegistration> applications{
            {{"SMOKE", "The browser smoke test", {}, 0},
             [](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                 return std::make_unique<SmokeSession>("launcher");
             }}};
        frames = run_launcher(runtime, std::move(applications), LaunchSelection{0, 0});
    } else {
        SmokeSession session("session");
        frames = run_session(runtime, session);
    }
    // Reached on Linux and Windows only.
    std::printf("kinetra-web-smoke: returned after %d frames\n", frames);
    return 0;
}
