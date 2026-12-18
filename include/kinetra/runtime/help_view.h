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
struct HelpStyle {
    Vec2 reference_view{300, 210};
    float width{286}, expanded_height{};
    Vec2 origin{4, 4}, text_origin{10, 10};
    std::string_view collapsed{"H: SHOW CONTROLS"};
    float collapsed_width{108};
    Color background{0.025f, 0.035f, 0.06f};
    Color text{0.9f, 0.93f, 1.f}, heading{0.55f, 1.f, 0.35f};
    std::string_view card{};
};

inline float help_scale(Vec2 viewport, const HelpStyle &style = {}) {
    return std::min({2.f, viewport.x / style.reference_view.x, viewport.y / style.reference_view.y});
}

inline ui::Rect help_rect(Vec2 viewport, std::size_t lines, bool expanded, const HelpStyle &style = {}) {
    const float scale = help_scale(viewport, style);
    const std::size_t count = expanded ? lines : 1;
    const Vec2 size{expanded ? style.width : style.collapsed_width,
                    expanded && style.expanded_height > 0 ? style.expanded_height
                                                          : static_cast<float>(12 + 10 * count)};
    return {style.origin * scale, size * scale};
}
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

inline void explain_help(ui::Frame &frame, Vec2 viewport, std::size_t lines, bool expanded,
                         const HelpStyle &style = {}) {
    frame.explain(help_rect(viewport, lines, expanded, style), style.card);
}
struct HelpOverlay {
    bool expanded{};
    void update(const Input &input) {
        if (ui_actions(input)[UiAction::help].started)
            expanded = !expanded;
    }
    void draw(Runtime &runtime, std::span<const std::string_view> lines, const HelpStyle &style = {}) const {
        draw_help(runtime, lines, expanded, style);
    }
    void explain(ui::Frame &frame, Vec2 viewport, std::size_t lines, const HelpStyle &style = {}) const {
        explain_help(frame, viewport, lines, expanded, style);
    }
};
}
