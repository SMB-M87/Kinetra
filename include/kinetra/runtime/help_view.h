#pragma once
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/frame.h>
#include <kinetra/view/actions.h>

#include <algorithm>
#include <cstddef>
#include <span>
#include <string_view>

namespace kinetra {
/// Appearance of the help panel. Sizes are panel pixels, scaled so that `reference_view`
/// fills the window (at most 2x).
struct HelpStyle {
    /// Window size in panel pixels at scale 1.
    Vec2 reference_view{300, 210};
    /// Expanded panel width; `expanded_height` zero sizes the height to the lines.
    float width{286}, expanded_height{};
    /// Top-left corner of the panel and of the first text line.
    Vec2 origin{4, 4}, text_origin{10, 10};
    /// Single line shown while collapsed.
    std::string_view collapsed{"H: SHOW CONTROLS"};
    /// Panel width while collapsed.
    float collapsed_width{108};
    /// Panel color.
    Color background{0.025f, 0.035f, 0.06f};
    /// Color of the lines, and of the first line (or the collapsed line).
    Color text{0.9f, 0.93f, 1.f}, heading{0.55f, 1.f, 0.35f};
    /// Id of the help panel's explain card (kinetra/view/ui/explain.h); empty for none.
    std::string_view card{};
};

/// Screen pixels per panel pixel of the help panel in `viewport`: `style.reference_view` fills
/// it, at most 2x.
inline float help_scale(Vec2 viewport, const HelpStyle &style = {}) {
    return std::min({2.f, viewport.x / style.reference_view.x, viewport.y / style.reference_view.y});
}

/// The help panel's rectangle in logical window pixels for `viewport`, showing `lines` lines
/// when `expanded` and the collapsed line otherwise.
inline ui::Rect help_rect(Vec2 viewport, std::size_t lines, bool expanded, const HelpStyle &style = {}) {
    const float scale = help_scale(viewport, style);
    const std::size_t count = expanded ? lines : 1;
    const Vec2 size{expanded ? style.width : style.collapsed_width,
                    expanded && style.expanded_height > 0 ? style.expanded_height
                                                          : static_cast<float>(12 + 10 * count)};
    return {style.origin * scale, size * scale};
}
/// Screen-space help content may include category headings and application sections.
/// Draw after world content; application bindings remain independent of the renderer.
///
/// Draws `lines` (10 panel pixels apart) when `expanded`, otherwise only the collapsed
/// line. The first line uses the heading color. The views must stay valid during the call.
inline void draw_help(Runtime &runtime, std::span<const std::string_view> lines, bool expanded,
                      const HelpStyle &style = {}) {
    const float scale = help_scale(runtime.camera.viewport, style);
    const std::size_t count = expanded ? lines.size() : 1;
    const auto &theme = ui::overlay_theme(runtime);
    ui::draw_frame(runtime, help_rect(runtime.camera.viewport, lines.size(), expanded, style),
                   {.fill = style.background}, scale);
    for (std::size_t row = 0; row < count; ++row)
        ui::draw_text(runtime, theme, ui::TextRole::body, expanded ? lines[row] : style.collapsed,
                      (style.text_origin + Vec2{0, static_cast<float>(row) * 10.f}) * scale, scale,
                      row == 0 ? style.heading : style.text);
}

/// Registers with `frame`, for explain mode, the help panel that draw_help() draws with the
/// same arguments, with `style.card`.
inline void explain_help(ui::Frame &frame, Vec2 viewport, std::size_t lines, bool expanded,
                         const HelpStyle &style = {}) {
    frame.explain(help_rect(viewport, lines, expanded, style), style.card);
}
/// Optional visibility controller for applications using the default H binding.
struct HelpOverlay {
    /// Whether the full help shows.
    bool expanded{};
    /// Toggles `expanded` when UiAction::help (H) starts this frame.
    void update(const Input &input) {
        if (ui_actions(input)[UiAction::help].started)
            expanded = !expanded;
    }
    /// Toggles `expanded` when `toggle` is pressed this frame. Kept for applications that
    /// still pass a key; remove in step L5 of SMB-M87/Kinetra#219.
    void update(const Input &input, Key toggle) {
        if (input.hit(toggle))
            expanded = !expanded;
    }
    /// Draws the help in its current state; see draw_help().
    void draw(Runtime &runtime, std::span<const std::string_view> lines, const HelpStyle &style = {}) const {
        draw_help(runtime, lines, expanded, style);
    }
    /// Registers the help panel in its current state; see explain_help().
    void explain(ui::Frame &frame, Vec2 viewport, std::size_t lines, const HelpStyle &style = {}) const {
        explain_help(frame, viewport, lines, expanded, style);
    }
};
} // namespace kinetra
