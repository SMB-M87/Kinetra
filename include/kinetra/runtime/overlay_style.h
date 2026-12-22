#pragma once

#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/view/ui/theme.h>

#include <algorithm>
#include <cmath>
#include <string_view>

namespace kinetra::overlay {
inline constexpr Color panel_color = ui::default_theme().colors.surface,
                       title_color = ui::default_theme().colors.title_bar;
inline constexpr Color border_color = ui::default_theme().colors.border,
                       rule_color = ui::default_theme().colors.rule;
inline constexpr Color band_color = ui::default_theme().colors.band,
                       section_color = ui::default_theme().colors.section;
inline constexpr Color text_color = ui::default_theme().colors.text,
                       bright_color = ui::default_theme().colors.bright,
                       dim_color = ui::default_theme().colors.dim;
inline constexpr Color accent_color = ui::default_theme().colors.accent,
                       value_color = ui::default_theme().colors.value,
                       on_color = ui::default_theme().colors.on;
inline constexpr Color button_color = ui::default_theme().colors.button;

inline constexpr Glyph arrow_closed = ui::default_theme().icon(ui::Icon::fold_closed),
                       arrow_open = ui::default_theme().icon(ui::Icon::fold_open);
inline constexpr Glyph check_off = ui::default_theme().icon(ui::Icon::check_off),
                       check_on = ui::default_theme().icon(ui::Icon::check_on);
inline constexpr Glyph radio_off = ui::default_theme().icon(ui::Icon::radio_off),
                       radio_on = ui::default_theme().icon(ui::Icon::radio_on);

inline Vec2 snapped(Vec2 point) {
    return {std::round(point.x), std::round(point.y)};
}

inline void draw_rectangle(Runtime &runtime, Vec2 corner, Vec2 size, Color color) {
    runtime.renderer().require_screen("Interface drawing");
    const Vec2 low{std::round(corner.x), std::round(corner.y)};
    const Vec2 high{std::round(corner.x + size.x), std::round(corner.y + size.y)};
    if (high.x <= low.x || high.y <= low.y)
        return;
    runtime.renderer().box(runtime.camera.screen_to_world((low + high) / 2),
                           (high - low) / 2 / runtime.camera.pixels_per_unit, 0, color);
}

inline void draw_outline(Runtime &runtime, Vec2 corner, Vec2 size, float thickness, Color color) {
    const float t = std::max(1.f, std::round(thickness));
    draw_rectangle(runtime, corner, {size.x, t}, color);
    draw_rectangle(runtime, corner + Vec2{0, size.y - t}, {size.x, t}, color);
    draw_rectangle(runtime, corner, {t, size.y}, color);
    draw_rectangle(runtime, corner + Vec2{size.x - t, 0}, {t, size.y}, color);
}

inline void draw_panel(Runtime &runtime, Vec2 corner, Vec2 size, float title_height, std::string_view title,
                       std::string_view hint, float scale) {
    ui::draw_titled_panel(runtime, ui::overlay_theme(runtime), {corner, size}, title_height, title, hint,
                          scale);
}
inline void draw_sign_button(Runtime &runtime, Vec2 corner, Vec2 size, char sign, float scale, bool lit) {
    ui::draw_sign_button(runtime, ui::overlay_theme(runtime), {corner, size}, glyph(sign), scale, lit);
}
inline void draw_text_button(Runtime &runtime, Vec2 corner, Vec2 size, std::string_view text, float scale,
                             bool lit) {
    ui::draw_text_button(runtime, ui::overlay_theme(runtime), {corner, size}, text, scale, lit);
}
}
