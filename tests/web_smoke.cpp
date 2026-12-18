// The browser smoke test of the web build (tools/web_smoke.mjs runs it in headless Chromium).
// The Runtime lives on main's stack, as in an application: on the web run_session() and
// run_launcher() never return, and the browser calls each frame after main was left.
// The page passes `--launcher` to run through run_launcher() instead of run_session(), and
// `--touch` for the touch page: on-screen controls whose every change it prints with the time
// of the frame, so the runner can touch it with two fingers and time each touch.
#include <kinetra/runtime/audio.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/launcher.h>
#include <kinetra/runtime/session.h>
#include <kinetra/runtime/sound.h>
#include <kinetra/runtime/ui/touch_controls.h>

#include <emscripten.h>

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
enum class Tool { place, count };

/// A move stick (bottom left) and a PLACE button (bottom right). Prints where they are once,
/// then one line for each frame in which touch changed something:
///   kinetra-web-smoke: touch <ms> fingers <n> move <x> <y> place <0|1> tap <x> <y>|none
/// with <ms> the frame's time on the page's performance.now() clock.
class TouchSession final : public Session {
  public:
    void advance(double, const Input &input, Camera2D &camera) override {
        actions_ = controls_.read(input, bindings_, actions_, camera.viewport);
        const auto states = controls_.states();
        if (!ready_) {
            ready_ = true;
            std::printf("kinetra-web-smoke: touch ready stick %.1f %.1f radius %.1f place %.1f %.1f viewport "
                        "%.0f %.0f\n",
                        double(states[0].center.x), double(states[0].center.y), double(states[0].radius),
                        double(states[1].center.x), double(states[1].center.y), double(camera.viewport.x),
                        double(camera.viewport.y));
        }
        bool changed = input.fingers.size() != fingers_;
        for (const Finger &finger : input.fingers)
            changed = changed || finger.started || finger.ended;
        fingers_ = input.fingers.size();
        if (!changed)
            return;
        const bool tap = actions_.point.started;
        std::printf("kinetra-web-smoke: touch %.1f fingers %zu move %.2f %.2f place %d tap %s\n",
                    emscripten_get_now(), fingers_, double(actions_.move.x), double(actions_.move.y),
                    actions_[Tool::place].held ? 1 : 0,
                    tap ? (std::to_string(actions_.point.position.x) + " " +
                           std::to_string(actions_.point.position.y))
                              .c_str()
                        : "none");
    }
    void render(Runtime &runtime) override {
        runtime.begin(background);
        controls_.draw(runtime, ui::default_theme());
        runtime.end();
    }
    std::string title() override { return "Kinetra web smoke: touch"; }

  private:
    ui::TouchControls<Tool> controls_{
        {ui::move_stick<Tool>(), ui::action_button(Tool::place, "PLACE", ui::TouchCorner::bottom_right)}};
    Bindings<Tool> bindings_{};
    Actions<Tool> actions_{};
    std::size_t fingers_ = 0;
    bool ready_ = false;
};
} // namespace

int main(int argc, char **argv) {
    const bool launcher = argc > 1 && std::string_view(argv[1]) == "--launcher";
    const bool touch = argc > 1 && std::string_view(argv[1]) == "--touch";
    Runtime runtime("Kinetra web smoke", 320, 240);
    int frames = 0;
    if (touch) {
        TouchSession session;
        frames = run_session(runtime, session);
    } else if (launcher) {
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
