#pragma once

#include <kinetra/runtime/debug_menu.h>
#include <kinetra/runtime/session.h>
#include <kinetra/runtime/sound.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/accessibility.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/ui/touch_target.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <variant>
#include <vector>

namespace kinetra {

struct ViewSettings;

struct ZoomRow {
    std::function<ZoomLimits()> limits;
    std::string card{};
};

struct ToggleRow {
    std::string label;
    bool *value{};
    std::string card{};
};

struct SliderRow {
    std::string label;
    float *value{};
    ui::SliderRange range{};
    std::string card{};
};

inline ToggleRow calm_mode_row(Accessibility &settings) {
    return ToggleRow{"CALM MODE", &settings.calm};
}

inline ToggleRow sound_row(SoundSettings &settings) {
    return ToggleRow{"SOUND", &settings.on};
}

inline SliderRow volume_row(SoundSettings &settings) {
    return SliderRow{"VOLUME", &settings.volume, ui::SliderRange{0, 1, 0.05f}};
}

struct ChoiceRow {
    std::string label;
    std::vector<std::string> options;
    std::function<std::size_t()> chosen;
    std::function<void(std::size_t)> choose;
    std::optional<UiAction> next{};
    std::string card{};
};

ChoiceRow view_row(ViewSettings &settings);

struct HelpSection {
    std::string label;
    std::vector<std::string> lines;
    std::string card{};
};

struct ActionRow {
    std::string label;
    std::function<void()> on_press;
    std::string info{};
    std::string card{};
};

struct SettingsCards {
    std::string panel{}, settings_button{}, debug_button{}, gif_button{};
    std::string leave{}, resume{}, exit{};
};

using SettingsRow = std::variant<ZoomRow, ToggleRow, SliderRow, HelpSection, ActionRow, ChoiceRow>;

struct LeaveAction {
    std::string label{"LAUNCHER"};
    SessionRequest request{SessionRequest::menu};
};

enum class ToolbarButton { settings, help, debug, gif };

enum class GifButton { hidden, shown };

enum class DebugButton { hidden, shown };

class SettingsOverlay {
  public:
    static constexpr float panel_width = 208;
    static constexpr float leave_x = 48, resume_x = 120, exit_x = 176;
    static constexpr float zoom_out_x = 171, zoom_in_x = 187;
    static constexpr float action_left = 12, action_label_limit = 92, action_padding = 12;
    static constexpr Vec2 debug_menu_origin{8, 32};
    static constexpr float toolbar_height = 24;
    static constexpr float settings_button_right = 64;
    static constexpr float help_button_right = settings_button_right + toolbar_height;
    static constexpr float debug_button_right = 136;
    static constexpr float gif_button_width = 34;
    static constexpr float toolbar_inset = 3;

    static constexpr ui::Rect toolbar_cell(float left, float right) {
        return {{left, 0}, {right - left, toolbar_height}};
    }
    static constexpr ui::Rect help_rect() {
        const float side = toolbar_height - 2 * toolbar_inset;
        return {{settings_button_right + toolbar_inset, toolbar_inset}, {side, side}};
    }
    static constexpr ui::Rect gif_cell(GifButton gif) {
        return gif == GifButton::shown ? toolbar_cell(help_button_right, help_button_right + gif_button_width)
                                       : ui::Rect{};
    }
    static constexpr ui::Rect debug_cell(GifButton gif) {
        const float shift = gif == GifButton::shown ? gif_button_width : 0;
        return toolbar_cell(help_button_right + shift, debug_button_right + shift);
    }
    static constexpr std::array<ui::Rect, 4> toolbar_targets(GifButton gif = GifButton::hidden,
                                                             DebugButton debug = DebugButton::shown) {
        return {toolbar_cell(0, settings_button_right), help_rect(),
                debug == DebugButton::shown ? debug_cell(gif) : ui::Rect{}, gif_cell(gif)};
    }
    static std::optional<ToolbarButton> toolbar_at(Vec2 point, Device device, float density = 1,
                                                   GifButton gif = GifButton::hidden,
                                                   DebugButton debug = DebugButton::shown);

    explicit SettingsOverlay(std::vector<SettingsRow> rows, bool *debug_mode = nullptr,
                             LeaveAction leave = {});

    bool update(const Input &input, Camera2D &camera);

    bool update_debug(const Input &input, Vec2 viewport, DebugMenu &menu,
                      std::span<const DebugEntry> entries);

    void show_gif_button(GifButton gif) { gif_ = gif; }
    GifButton gif_button() const { return gif_; }
    bool gif_pressed() const { return gif_pressed_; }
    bool pointer_taken() const { return pointer_taken_; }
    DebugButton debug_button() const {
        return gif_ == GifButton::hidden || (debug_mode_ && *debug_mode_) ? DebugButton::shown
                                                                          : DebugButton::hidden;
    }

    void draw(Runtime &runtime) const;
    void draw(Runtime &runtime, const ui::Theme &theme) const;
    void explain(ui::Frame &frame, Vec2 viewport, const SettingsCards &cards = {}) const;

    bool visible() const { return visible_; }

    SessionRequest request() const { return request_; }
    void clear_request() { request_ = SessionRequest::none; }

    static float scale(Vec2 viewport, float density = 1, float panel_height = 0);
    Vec2 half_extent() const;
    float row_y(std::size_t index) const;
    float actions_y() const;
    Vec2 screen_point(Vec2 viewport, Vec2 point) const;
    Vec2 row_point(Vec2 viewport, std::size_t index) const;
    Vec2 row_point(Vec2 viewport, std::size_t index, float x) const;
    static constexpr float slider_left = 12, slider_right = 196;
    ui::Rect choice_rect(std::size_t index, std::size_t option) const;
    std::size_t focus() const { return focus_; }
    static constexpr std::size_t no_focus = static_cast<std::size_t>(-1);
    const std::vector<std::string> &info_lines(std::size_t index) const;
    Vec2 info_origin(std::size_t index) const;
    float action_right(std::size_t index) const;

    bool expanded(std::size_t index) const;

  private:
    std::vector<SettingsRow> rows_;
    LeaveAction leave_;
    std::vector<bool> expanded_;
    struct Info {
        std::vector<std::string> lines;
        bool beside{};
    };
    std::vector<Info> info_;
    std::size_t focus_{no_focus};
    std::size_t dragging_{no_focus};
    std::optional<std::int64_t> drag_finger_{};
    bool *debug_mode_;
    bool visible_{};
    bool modal_{};
    bool control_armed_{};
    bool debug_open_{};
    GifButton gif_{GifButton::hidden};
    bool gif_pressed_{}, gif_held_{}, pointer_taken_{};
    SessionRequest request_{SessionRequest::none};
    Vec2 pointer_{-1, -1};
    float density_{1};

    std::vector<float> layout() const;
    void apply(std::size_t index, float x);
    void navigate(const Actions<> &ui, Camera2D &camera);
};

}
