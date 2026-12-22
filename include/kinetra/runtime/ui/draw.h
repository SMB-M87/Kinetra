#pragma once

#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/view/ui/layout.h>
#include <kinetra/view/ui/theme.h>

#include <algorithm>
#include <cmath>
#include <string_view>

namespace kinetra::ui {

inline const Theme &overlay_theme(const Runtime &runtime) {
    return runtime.theme();
}

struct FrameStyle {
    Color fill{};
    Color border{0, 0, 0, 0};
    float border_width{0};
    float radius{0};
    Color shadow{0, 0, 0, 0};
    Vec2 shadow_offset{};
    float shadow_blur{0};
};

constexpr FrameStyle panel_frame(const Theme &theme) {
    const auto &m = theme.metrics;
    return {theme.colors.surface, theme.colors.border, m.border_width, m.corner_radius, m.shadow,
            m.shadow_offset,      m.shadow_blur};
}

constexpr FrameStyle control_frame(const Theme &theme, bool lit) {
    return {lit ? theme.colors.band : theme.colors.button, lit ? theme.colors.accent : theme.colors.border,
            theme.metrics.border_width, theme.metrics.corner_radius};
}

constexpr float inner_radius(const Theme &theme) {
    return std::max(0.f, theme.metrics.corner_radius - theme.metrics.border_width);
}

void draw_top_rounded(Runtime &runtime, Rect rect, Color color, float radius, float scale);

void draw_frame(Runtime &runtime, Rect rect, const FrameStyle &style, float scale);

inline void draw_icon(Runtime &runtime, const Theme &theme, Icon which, Vec2 corner, float scale,
                      Color color) {
    draw_glyph(runtime, theme.icon(which), {std::round(corner.x), std::round(corner.y)}, scale, color);
}

constexpr float text_width(const Theme &theme, TextRole role, std::string_view text) {
    const float width = theme.font == FontStyle::pixel ? bitmap_text_width(text) : kinetra::text_width(text);
    return width * theme.style(role).size;
}

inline float drawn_text_width(Runtime &runtime, const Theme &theme, TextRole role, std::string_view text) {
    const float width =
        theme.font == FontStyle::pixel ? bitmap_text_width(text) : kinetra::drawn_text_width(runtime, text);
    return width * theme.style(role).size;
}

constexpr float text_height(const Theme &theme, TextRole role) {
    return font::cap_height * theme.style(role).size;
}

inline void draw_text(Runtime &runtime, const Theme &theme, TextRole role, std::string_view text, Vec2 origin,
                      float scale, Color color) {
    const Vec2 at{std::round(origin.x), std::round(origin.y)};
    const float size = scale * theme.style(role).size;
    if (theme.font == FontStyle::pixel)
        draw_bitmap_text(runtime, text, at, size, color);
    else
        kinetra::draw_text(runtime, text, at, size, color);
}

inline void draw_text(Runtime &runtime, const Theme &theme, TextRole role, std::string_view text, Vec2 origin,
                      float scale) {
    draw_text(runtime, theme, role, text, origin, scale, theme.style(role).color);
}

void draw_titled_panel(Runtime &runtime, const Theme &theme, Rect rect, float title_height,
                       std::string_view title, std::string_view hint, float scale);
void draw_sign_button(Runtime &runtime, const Theme &theme, Rect rect, const IconBitmap &sign, float scale,
                      bool lit);
void draw_text_button(Runtime &runtime, const Theme &theme, Rect rect, std::string_view text, float scale,
                      bool lit);
void draw_text_button(Runtime &runtime, const Theme &theme, Rect rect, std::string_view text, float scale,
                      const FrameStyle &style, Color color);
void draw_icon_button(Runtime &runtime, const Theme &theme, Rect rect, Icon icon, float scale, bool lit);
void draw_icon_text_button(Runtime &runtime, const Theme &theme, Rect rect, Icon icon, std::string_view text,
                           float scale, bool lit);
}
