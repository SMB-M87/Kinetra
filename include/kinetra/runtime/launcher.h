#pragma once

#include <functional>
#include <kinetra/runtime/attract.h>
#include <kinetra/runtime/session.h>
#include <kinetra/runtime/ui/cards.h>
#include <kinetra/view/accessibility.h>
#include <kinetra/view/motion.h>
#include <kinetra/view/ui/layout.h>
#include <kinetra/view/ui/theme.h>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra {
inline constexpr std::string_view launcher_window_title = "Launcher";
#ifdef __EMSCRIPTEN__
inline constexpr bool program_exits = false;
#else
inline constexpr bool program_exits = true;
#endif
struct LaunchEntry {
    std::string name{};
    std::optional<std::size_t> configuration{};
    std::vector<LaunchEntry> entries{};
    std::string text{};
    std::shared_ptr<const RgbaImage> preview{};
};
struct LaunchChoice {
    std::string name;
    std::string description;
    std::vector<std::string> configurations;
    std::size_t default_configuration{};
    std::shared_ptr<const RgbaImage> preview{};
    std::vector<LaunchEntry> entries{};
    std::optional<Color> accent{};
};
struct LaunchSelection {
    std::size_t application{}, configuration{};
};
struct MenuLayout {
    static constexpr std::size_t page_size = 4;
    explicit MenuLayout(Vec2 viewport, std::size_t cards = 1);
    float scale{};
    std::size_t columns{}, rows{};
    std::size_t pages{};
    ui::Rect card(std::size_t slot) const;
    std::optional<std::size_t> slot_at(Vec2 point) const;
    ui::Rect top_bar{};
    ui::Rect launcher_button{}, exit_button{};
    ui::Rect previous_page{}, next_page{};
    Vec2 dot(std::size_t page) const;

  private:
    ui::Rect shelf_{};
    Vec2 card_size_{};
    float gap_{};
};
enum class LauncherButton {
    configuration_page,
    every_page,
};
enum class FooterButton { launcher, exit };
inline constexpr double card_overlay_seconds = 0.18;
inline constexpr float card_overlay_slide = 12;
inline constexpr double screen_fade_seconds = 0.25;
class ScreenFade {
  public:
    void start(const ui::Motion &motion) {
        fade_.emplace(screen_fade_seconds);
        fade_->open();
        advance(0, motion);
    }
    void advance(double real_seconds, const ui::Motion &motion) {
        if (!fade_)
            return;
        fade_->advance(real_seconds, motion);
        if (fade_->settled())
            fade_.reset();
    }
    bool fading() const { return fade_.has_value(); }
    float opacity() const { return fade_ ? ease_out_cubic(fade_->progress()) : 1.f; }

  private:
    std::optional<Transition> fade_;
};
class LaunchMenu {
  public:
    explicit LaunchMenu(std::vector<LaunchChoice> choices, std::string heading = "KINETRA LAUNCHER",
                        LauncherButton launcher = LauncherButton::configuration_page);
    std::optional<LaunchSelection> update(const Input &input, Vec2 viewport, std::string_view error = {});
    void advance(double real_seconds, const ui::Motion &motion);
    float overlay_shown() const;
    std::size_t selected() const;
    std::optional<std::size_t> overlay_card() const { return overlay_; }
    std::optional<ui::CardOverlayLayout> overlay(Vec2 viewport) const;
    std::optional<LaunchSelection> overlay_selection() const;
    bool exit_requested() const { return exit_requested_; }
    bool error_closed() const { return error_closed_; }
    bool took_click() const { return took_click_; }
    double error_first_line() const { return error_first_line_; }
    bool launcher_requested() const { return launcher_requested_; }
    bool shows(FooterButton button) const;
    void show_exit(bool shown) { exit_shown_ = shown; }
    bool configuring() const { return depth_ > 0; }
    std::size_t depth() const { return depth_; }
    void show_configurations(LaunchSelection selection);
    void replace_choice(std::size_t application, LaunchChoice choice);
    std::size_t application() const { return application_; }
    std::size_t configuration() const { return configurations_[application_]; }
    std::size_t row_count() const;
    std::string_view row_name(std::size_t row) const;
    std::string_view row_text(std::size_t row) const;
    const std::shared_ptr<const RgbaImage> &row_preview(std::size_t row) const;
    std::string_view page_title() const;
    std::size_t page() const { return selected() / MenuLayout::page_size; }
    std::string_view description() const;
    MenuLayout layout(Vec2 viewport) const;
    void draw(Runtime &runtime, std::string_view error = {},
              const std::function<void(Runtime &, ui::Rect)> &picture = {},
              const std::function<void(Runtime &)> &panel = {}) const;

  private:
    std::vector<LaunchChoice> choices_;
    std::string heading_;
    std::vector<std::size_t> configurations_;
    std::vector<std::vector<std::size_t>> paths_;
    LauncherButton launcher_;
    std::size_t application_{}, depth_{};
    std::optional<std::size_t> overlay_;
    bool exit_requested_{}, launcher_requested_{}, error_closed_{}, took_click_{};
    Vec2 pointer_{-1, -1};
    Vec2 real_pointer_{-1, -1};
    std::string error_text_;
    double error_first_line_{};
    bool settle_pointer_{};
    bool exit_shown_{true};
    Transition overlay_motion_{card_overlay_seconds};
    std::optional<std::size_t> animated_overlay_;
    std::size_t animated_depth_{}, animated_application_{};

    const std::vector<LaunchEntry> &page_entries() const;
    bool animates_overlay() const;
    std::optional<std::size_t> drawn_overlay() const;
    void highlight(std::size_t row);
    std::optional<LaunchSelection> start();
};
struct ApplicationRegistration {
    LaunchChoice choice;
    std::function<std::unique_ptr<Session>(Camera2D &, std::size_t)> create;
    std::optional<ui::Theme> theme{};
    std::function<std::unique_ptr<Session>(Camera2D &, std::size_t)> preview{};
    std::function<LaunchChoice()> refresh{};
};
enum class SessionStep {
    running,
    menu,
    exit,
};
class SessionHost {
  public:
    explicit SessionHost(std::vector<ApplicationRegistration> applications, bool exits = program_exits);
    bool exits() const { return exits_; }
    std::vector<LaunchChoice> choices() const;
    void start(LaunchSelection selection, Camera2D &camera);
    void return_to_menu();
    void refresh(std::size_t application, LaunchMenu &menu);
    Session *session() const { return session_.get(); }
    std::optional<LaunchSelection> selection() const { return selection_; }
    void advance(double elapsed, const Input &input, Camera2D &camera);
    SessionStep step(double elapsed, const Input &input, Camera2D &camera, LaunchMenu &menu);
    void preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera);
    Session *preview_session() const { return preview_.get(); }
    std::optional<LaunchSelection> preview_selection() const { return preview_selection_; }
    bool preview_ready() const { return preview_ && preview_frames_ > 0; }
    void draw_preview(Runtime &runtime, ui::Rect picture, const Accessibility &settings = {});
    void release_preview();

  private:
    std::vector<ApplicationRegistration> applications_;
    bool exits_;
    std::unique_ptr<Session> session_;
    std::optional<LaunchSelection> selection_;
    bool fresh_{};
    std::unique_ptr<Session> preview_;
    std::optional<LaunchSelection> preview_selection_;
    Camera2D preview_camera_;
    std::size_t preview_frames_{};
};
struct LauncherBindings {
    bool menu_action = true;
    bool escape_closes_menu = true;
    bool exits = program_exits;
    std::shared_ptr<const Accessibility> accessibility{};
    AttractSettings attract{};
};
int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,
                 std::optional<LaunchSelection> initial = std::nullopt, int frame_limit = 0,
                 LauncherBindings bindings = {});
}
