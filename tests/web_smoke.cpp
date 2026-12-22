#include <kinetra/runtime/audio.h>
#include <kinetra/runtime/debug_menu.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/launcher.h>
#include <kinetra/runtime/lit_scene.h>
#include <kinetra/runtime/renderer.h>
#include <kinetra/runtime/scene.h>
#include <kinetra/runtime/session.h>
#include <kinetra/runtime/settings_view.h>
#include <kinetra/runtime/solids.h>
#include <kinetra/runtime/sound.h>
#include <kinetra/runtime/ui/touch_controls.h>
#include <kinetra/view/mesh.h>
#include <kinetra/view/view_switch.h>

#include <emscripten.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {
using namespace kinetra;

constexpr int checked_frame = 3, last_frame_for_history = 300;
constexpr FrameHistorySettings kept{.seconds = 1, .frames_per_second = 20, .longest_side = 200};
constexpr Color background{0.2f, 0.6f, 0.9f, 1};
constexpr Vec2 block_offset{-4, 1};
constexpr float block_height = 1;
constexpr Vec2 disc_offset{-1, -0.6f};
constexpr Vec2 disc_radii{0.2f, 0.7f};
constexpr Vec2 mark_offset{0.3f, 0};
constexpr Vec2 ball_offset{4, 1};
constexpr float ball_radius = 1;
constexpr ui::Rect lit_window{{0, 0}, {64, 48}};
constexpr EyeView lit_eye{{0, -6, 1}};
constexpr ui::Rect horizon_window{{0, 180}, {80, 60}};
constexpr EyeView horizon_eye{{0, 0, 4}};
constexpr ui::Rect mural_window{{0, 130}, {64, 48}};

class SmokeSession final : public Session {
  public:
    explicit SmokeSession(std::string mode) : mode_(std::move(mode)) {}
    ~SmokeSession() override { std::printf("kinetra-web-smoke: %s session destroyed\n", mode_.c_str()); }

    void advance(double elapsed, const Input &, Camera2D &) override {
        if (elapsed < 0)
            fail("negative frame time");
        if (done_ && !exit_seen_) {
            exit_seen_ = true;
            std::printf("kinetra-web-smoke: %s asks to exit\n", mode_.c_str());
        }
    }
    void render(Runtime &runtime) override {
        if (frames_ == 0) {
            runtime.audio().play(sounds::click());
            runtime.history().keep(kept);
        }
        if (done_)
            fail("drawn after asking to exit");
        runtime.reader().read_back(true);
        runtime.begin(background);
        const SceneCamera eye{runtime.camera, angled_view};
        const SceneCamera near_eye{runtime.camera, perspective_view};
        const Vec2 block = runtime.camera.position + block_offset;
        const Vec2 ball = runtime.camera.position + ball_offset;
        {
            const auto scene = runtime.scene(angled_view);
            runtime.renderer().box(block, {1.5f, 1.5f}, 0, {0, 0, 0});
            runtime.renderer().ellipse(block + disc_offset, disc_radii, 0, {0, 0, 1});
            runtime.solids().box(block, {0.5f, 0.5f}, 0, {0, block_height}, {1, 0, 0});
            runtime.solids().circle(block + Vec2{0, 1}, 0.5f, {0, block_height}, {0, 1, 0});
            {
                const auto on_floor = runtime.raised(0, BehindSolids::hidden);
                runtime.renderer().box(block + Vec2{0, block_height}, {0.1f, 0.1f}, 0, {0, 0, 1});
            }
            const auto on_top = runtime.raised(block_height, BehindSolids::hidden);
            runtime.renderer().box(block + mark_offset, {0.1f, 0.1f}, 0, {0, 0, 1});
        }
        {
            const auto scene = runtime.scene(perspective_view);
            runtime.renderer().box(ball, {1.5f, 1.5f}, 0, {0, 0, 0});
            runtime.solids().mesh(ball_, at_height(ball, 0), {ball_radius, ball_radius, 2 * ball_radius}, 0,
                                  {0, 1, 0});
            runtime.solids().box(ball + Vec2{0, 1.2f}, {0.5f, 0.1f}, 0, {0, 0.5f}, {1, 0, 0});
        }
        draw_lit(runtime, lit_window, lit_scene_, lit_eye);
        draw_lit(runtime, horizon_window, horizon_scene_, horizon_eye);
        draw_lit(runtime, mural_window, mural_scene_, lit_eye);
        runtime.end();
        if (++frames_ > checked_frame)
            check_history(runtime);
        if (frames_ != checked_frame)
            return;
        check_scene(runtime, *eye.screen(at_height(block, block_height)),
                    *eye.screen(at_height(block + Vec2{0, 0.5f}, 0.2f)),
                    *eye.screen(at_height(block + mark_offset, block_height)));
        check_disc(runtime, *eye.screen(at_height(block + disc_offset + Vec2{0, 0.5f}, 0)),
                   *eye.screen(at_height(block + disc_offset + Vec2{0.35f, 0}, 0)));
        check_mesh(runtime, *near_eye.screen(at_height(ball, 2 * ball_radius)),
                   *near_eye.screen(at_height(ball + Vec2{0, 1.2f}, 0.2f)),
                   *near_eye.screen(at_height(ball + Vec2{1.3f, -1.3f}, 0)));
        check_lit_scene(runtime);
        check_horizon(runtime);
        check_mural(runtime);
        const FramePixels &frame = runtime.reader().frame();
        const auto pixel = frame.pixel(frame.width / 2, frame.height / 2);
        if (is_background(pixel[0], pixel[1], pixel[2]))
            std::printf("kinetra-web-smoke: ok %s %dx%d, audio %s\n", mode_.c_str(), frame.width,
                        frame.height, runtime.audio().available() ? "open" : runtime.audio().error().c_str());
        else
            fail("pixel " + std::to_string(pixel[0]) + " " + std::to_string(pixel[1]) + " " +
                 std::to_string(pixel[2]));
    }
    std::string title() override { return "Kinetra web smoke"; }
    SessionRequest request() const override { return done_ ? SessionRequest::exit : SessionRequest::none; }

  private:
    static std::array<int, 3> at(const Runtime &runtime, Vec2 point) {
        const FramePixels &frame = runtime.reader().frame();
        const auto pixel = frame.pixel(int(point.x * float(frame.width) / runtime.camera.viewport.x),
                                       int(point.y * float(frame.height) / runtime.camera.viewport.y));
        return {pixel[0], pixel[1], pixel[2]};
    }
    static bool is_background(int red, int green, int blue) {
        const auto near = [](int value, int expected) {
            return value >= expected - 1 && value <= expected + 1;
        };
        return near(red, 51) && near(green, 153) && near(blue, 230);
    }
    void check_history(const Runtime &runtime) {
        const auto frames = runtime.history().frames();
        if (frames.empty()) {
            if (frames_ == last_frame_for_history)
                fail("no frame was kept");
            return;
        }
        const KeptFrame &frame = *frames.front();
        const auto rgba = frame.rgba();
        const auto width = static_cast<std::size_t>(frame.width()),
                   height = static_cast<std::size_t>(frame.height());
        const std::size_t middle = (height / 2 * width + width / 2) * 4;
        if (is_background(rgba[middle], rgba[middle + 1], rgba[middle + 2]))
            std::printf("kinetra-web-smoke: history ok %s %dx%d after %d frames\n", mode_.c_str(),
                        frame.width(), frame.height(), frames_);
        else
            fail("the kept frame has another color");
        done_ = true;
    }
    void check_scene(const Runtime &runtime, Vec2 top, Vec2 hidden, Vec2 mark) {
        if (at(runtime, top)[0] != 255 || at(runtime, top)[1] != 0)
            fail("the block's top face has another color");
        if (at(runtime, hidden)[1] != 0)
            fail("a far solid shines through the near block");
        if (at(runtime, mark) != std::array{0, 0, 255})
            fail("the mark on the block has another color");
    }
    void check_disc(const Runtime &runtime, Vec2 inside, Vec2 beside) {
        if (at(runtime, inside) != std::array{0, 0, 255} || at(runtime, beside) != std::array{0, 0, 0})
            fail("the squeezed disc has another shape");
    }
    void check_mesh(const Runtime &runtime, Vec2 top, Vec2 hidden, Vec2 floor) {
        const auto lit = at(runtime, top);
        if (lit[0] != 0 || lit[1] < 250 || lit[2] != 0)
            fail("the top of the free mesh has another color");
        if (at(runtime, hidden)[0] != 0)
            fail("a far solid shines through the free mesh");
        if (at(runtime, floor) != std::array{0, 0, 0})
            fail("the floor under the free mesh has another color");
    }
    static void draw_lit(Runtime &runtime, ui::Rect window, const LitScene &scene, const EyeView &view) {
        Camera2D camera;
        camera.viewport = window.size;
        runtime.draw_into(window, camera, [&] {
            runtime.begin({0, 0, 0});
            runtime.draw(scene, EyeCamera{view, window.size});
            runtime.end();
        });
    }
    void check_horizon(const Runtime &runtime) {
        constexpr int softest_line = 14, ground_and_sky = 60;
        const auto row = [&](float y) {
            return at(runtime, horizon_window.corner + Vec2{horizon_window.size.x / 2, y + 0.5f});
        };
        const auto apart = [](std::array<int, 3> a, std::array<int, 3> b) {
            return std::max({std::abs(a[0] - b[0]), std::abs(a[1] - b[1]), std::abs(a[2] - b[2])});
        };
        int steepest = 0;
        for (float y = 0; y + 1 < horizon_window.size.y; ++y)
            steepest = std::max(steepest, apart(row(y), row(y + 1)));
        if (steepest > softest_line)
            fail("the sky meets the haze with a line of " + std::to_string(steepest));
        if (apart(row(0), row(horizon_window.size.y - 1)) < ground_and_sky)
            fail("the lit ground has the color of the sky");
    }
    void check_lit_scene(const Runtime &runtime) {
        const EyeCamera eye{lit_eye, lit_window.size};
        const auto lit_at = [&](Vec3 point) {
            return at(runtime, lit_window.corner + eye.screen(point).value());
        };
        const auto sky = lit_at({0, 10, 5}), shaded = lit_at({0, -1, 0.5f}), ball = lit_at({1.5f, 0, 1.3f});
        if (sky[2] <= sky[0] || sky[0] < 60)
            fail("the lit scene has no blue sky");
        if (shaded[0] < 30 || shaded[1] < 30 || shaded[2] < 30)
            fail("a lit face turned away from the sun is black");
        if (ball[0] < 60 || ball[0] <= 2 * ball[2])
            fail("the moving piece of the lit scene has another color");
        if (lit_at({-3, -1, 0})[0] - lit_at({-0.2f, -1.8f, 0})[0] < 20)
            fail("a block of the lit scene casts no shadow");
    }
    void check_mural(const Runtime &runtime) {
        const EyeCamera eye{lit_eye, mural_window.size};
        const auto seen = [&](Vec3 point) {
            return at(runtime, mural_window.corner + eye.screen(point).value());
        };
        const auto left = seen({-0.5f, -1, 0.5f}), right = seen({0.5f, -1, 0.5f}),
                   wood = seen({0, -1, 0.05f});
        if (left[0] <= 2 * left[2] || right[2] <= 2 * right[0])
            fail("the mural of the lit scene has other colors");
        if (wood[0] <= wood[2] || wood[2] < 10)
            fail("the wood below the mural has another color");
    }
    void fail(const std::string &why) {
        std::printf("kinetra-web-smoke: FAIL %s %s\n", mode_.c_str(), why.c_str());
        done_ = true;
    }
    std::string mode_;
    static Mesh ground_mesh() {
        Mesh ground = box_mesh();
        for (auto &vertex : ground.vertices)
            vertex.position = {vertex.position.x * 1000, vertex.position.y * 1000, vertex.position.z - 1};
        return ground;
    }

    static LitScene lit_scene() {
        const auto lit = [](Mesh mesh) {
            return std::make_shared<const LitMesh>(SurfaceMesh{std::move(mesh), {}});
        };
        LitScene scene;
        scene.light.toward_sun = {0.2f, 1, 0.6f};
        scene.fixed = {{lit(box_mesh()), {}}, {lit(ground_mesh()), {}}};
        scene.moving = {{lit(sphere_mesh()), {{1, 0.3f, 0.2f}}, {{1.5f, 0, 1}, {}}}};
        return scene;
    }

    static LitScene horizon_scene() {
        LitScene scene;
        scene.light.haze = {8, 300};
        scene.fixed = {
            {std::make_shared<const LitMesh>(SurfaceMesh{ground_mesh(), {}}), {{0.2f, 0.25f, 0.1f}}}};
        return scene;
    }

    static LitScene mural_scene() {
        constexpr std::array<std::uint8_t, 8> red_and_blue{230, 30, 30, 255, 30, 30, 230, 255};
        Surface surface = made_of(Material::wood);
        surface.mural = Mural{{0, -1, 0.5f}, {1.8f, 0, 0}, {0, 0, 0.7f}};
        LitScene scene;
        scene.light.toward_sun = {0.2f, -1, 0.6f};
        scene.murals = std::make_shared<const RgbaImage>(2, 1, red_and_blue);
        scene.fixed = {{std::make_shared<const LitMesh>(SurfaceMesh{box_mesh(), {}}), surface}};
        return scene;
    }

    std::shared_ptr<const SolidMesh> ball_ = std::make_shared<const SolidMesh>(sphere_mesh());
    LitScene lit_scene_ = lit_scene(), horizon_scene_ = horizon_scene(), mural_scene_ = mural_scene();
    int frames_ = 0;
    bool done_ = false;
    bool exit_seen_ = false;
};
enum class Tool { place, count };

class TouchSession final : public Session {
  public:
    void advance(double, const Input &input, Camera2D &camera) override {
        actions_ = controls_.read(input, bindings_, actions_, camera.viewport);
        const auto states = controls_.states();
        if (!ready_) {
            ready_ = true;
            std::printf("kinetra-web-smoke: touch ready stick %.1f %.1f radius %.1f place %.1f %.1f viewport "
                        "%.0f %.0f density %.2f panel %.3f\n",
                        double(states[0].center.x), double(states[0].center.y), double(states[0].radius),
                        double(states[1].center.x), double(states[1].center.y), double(camera.viewport.x),
                        double(camera.viewport.y), double(input.density),
                        double(DebugMenu::scale(camera.viewport, input.density)));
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

class ViewSession final : public Session {
  public:
    void advance(double elapsed, const Input &input, Camera2D &camera) override {
        overlay_.update(input, camera);
        const bool chosen = settings_.mode != view_.mode();
        view_.follow(settings_.mode);
        view_.advance(elapsed, {});
        if (chosen || !ready_)
            std::printf("kinetra-web-smoke: view %s\n", std::string(view_name(view_.mode())).c_str());
        ready_ = true;
    }
    void render(Runtime &runtime) override {
        runtime.begin(background);
        {
            const auto scene = runtime.scene(view_.view());
            runtime.solids().box({0, 0}, {1, 1}, 0, {0, block_height}, {1, 0, 0});
        }
        overlay_.draw(runtime);
        runtime.end();
    }
    std::string title() override { return "Kinetra web smoke: view"; }

  private:
    ViewSettings settings_;
    ViewSwitch view_;
    SettingsOverlay overlay_{{view_row(settings_)}};
    bool ready_ = false;
};
}

int main(int argc, char **argv) {
    const bool launcher = argc > 1 && std::string_view(argv[1]) == "--launcher";
    const bool touch = argc > 1 && std::string_view(argv[1]) == "--touch";
    const bool view = argc > 1 && std::string_view(argv[1]) == "--view";
    Runtime runtime("Kinetra web smoke", 320, 240);
    int frames = 0;
    if (touch) {
        TouchSession session;
        frames = run_session(runtime, session);
    } else if (view) {
        ViewSession session;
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
    std::printf("kinetra-web-smoke: returned after %d frames\n", frames);
    return 0;
}
