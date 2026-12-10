#pragma once
// The drawn style the screen-space overlays share: colors, state marks and panel pieces.
// The settings panel and the debug menu draw with these, so they look like one program.

#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/view/ui/theme.h>

#include <algorithm>
#include <cmath>
#include <string_view>

namespace kinetra::overlay {
// The constants below are the default theme's (view/ui/theme.h): the panels that do not
// draw through the UI kit yet keep the kit's look this way.
/// Panel body and title bar.
inline constexpr Color panel_color = ui::default_theme().colors.surface,
                       title_color = ui::default_theme().colors.title_bar;
/// Panel outline, and the line that sets rows apart.
inline constexpr Color border_color = ui::default_theme().colors.border,
                       rule_color = ui::default_theme().colors.rule;
/// Background of the row under the pointer, and of a section heading.
inline constexpr Color band_color = ui::default_theme().colors.band,
                       section_color = ui::default_theme().colors.section;
/// Row text, text of the row or button under the pointer and of headings, and text that
/// cannot be clicked.
inline constexpr Color text_color = ui::default_theme().colors.text,
                       bright_color = ui::default_theme().colors.bright,
                       dim_color = ui::default_theme().colors.dim;
/// The button under the pointer, a value, and a mark that is on.
inline constexpr Color accent_color = ui::default_theme().colors.accent,
                       value_color = ui::default_theme().colors.value,
                       on_color = ui::default_theme().colors.on;
/// Background of a button that is not under the pointer.
inline constexpr Color button_color = ui::default_theme().colors.button;

/// State marks in the bitmap font's cell: a group that is closed or open, a check box and
/// a radio mark, each off and on.
inline constexpr Glyph arrow_closed = ui::default_theme().icon(ui::Icon::fold_closed),
                       arrow_open = ui::default_theme().icon(ui::Icon::fold_open);
inline constexpr Glyph check_off = ui::default_theme().icon(ui::Icon::check_off),
                       check_on = ui::default_theme().icon(ui::Icon::check_on);
inline constexpr Glyph radio_off = ui::default_theme().icon(ui::Icon::radio_off),
                       radio_on = ui::default_theme().icon(ui::Icon::radio_on);

/// `point` moved to the nearest whole pixel. Text and marks start on whole pixels, so a font
/// pixel never has an edge on a pixel center, where it would be drawn or not by chance.
inline Vec2 snapped(Vec2 point) {
    return {std::round(point.x), std::round(point.y)};
}

/// Filled rectangle in logical screen pixels, from its top-left corner. Edges are rounded to
/// whole pixels, so neighboring pieces meet without a seam; a rectangle that rounds to
/// nothing is not drawn.
inline void draw_rectangle(Runtime &runtime, Vec2 corner, Vec2 size, Color color) {
    const Vec2 low{std::round(corner.x), std::round(corner.y)};
    const Vec2 high{std::round(corner.x + size.x), std::round(corner.y + size.y)};
    if (high.x <= low.x || high.y <= low.y)
        return;
    runtime.renderer().box(runtime.camera.screen_to_world((low + high) / 2),
                           (high - low) / 2 / runtime.camera.pixels_per_unit, 0, color);
}

/// Outline of a rectangle, drawn inside it, `thickness` screen pixels wide and at least one.
inline void draw_outline(Runtime &runtime, Vec2 corner, Vec2 size, float thickness, Color color) {
    const float t = std::max(1.f, std::round(thickness));
    draw_rectangle(runtime, corner, {size.x, t}, color);
    draw_rectangle(runtime, corner + Vec2{0, size.y - t}, {size.x, t}, color);
    draw_rectangle(runtime, corner, {t, size.y}, color);
    draw_rectangle(runtime, corner + Vec2{size.x - t, 0}, {t, size.y}, color);
}

/// A panel: body, a title bar of `title_height` with `title` at its left and the dimmer
/// `hint` at its right, and an outline. Positions and sizes are screen pixels; `scale` is
/// the screen pixels per font pixel of the text, which sits `scale` × 6 from the edges.
inline void draw_panel(Runtime &runtime, Vec2 corner, Vec2 size, float title_height, std::string_view title,
                       std::string_view hint, float scale) {
    draw_rectangle(runtime, corner, size, panel_color);
    draw_rectangle(runtime, corner, {size.x, title_height}, title_color);
    const float text_top = (title_height - 7 * scale) / 2;
    draw_text(runtime, title, snapped(corner + Vec2{6 * scale, text_top}), scale, bright_color);
    draw_text(runtime, hint,
              snapped(corner + Vec2{size.x - (6 + drawn_text_width(runtime, hint)) * scale, text_top}), scale,
              dim_color);
    draw_outline(runtime, corner, size, scale, border_color);
}

/// A small button showing `sign`, a character of the bitmap font, centered in a box of
/// `size` screen pixels; `lit` draws it as the button under the pointer.
inline void draw_sign_button(Runtime &runtime, Vec2 corner, Vec2 size, char sign, float scale, bool lit) {
    draw_rectangle(runtime, corner, size, lit ? accent_color : button_color);
    draw_glyph(runtime, glyph(sign),
               snapped(corner + Vec2{(size.x - 5 * scale) / 2, (size.y - 7 * scale) / 2}), scale,
               lit ? panel_color : text_color);
}

/// A button with centered text and an outline, in a box of `size` screen pixels; `lit` draws
/// it as the button under the pointer.
inline void draw_text_button(Runtime &runtime, Vec2 corner, Vec2 size, std::string_view text, float scale,
                             bool lit) {
    draw_rectangle(runtime, corner, size, lit ? band_color : button_color);
    draw_outline(runtime, corner, size, scale, lit ? accent_color : border_color);
    draw_text(runtime, text,
              snapped(corner +
                      Vec2{(size.x - drawn_text_width(runtime, text) * scale) / 2, (size.y - 7 * scale) / 2}),
              scale, lit ? bright_color : text_color);
}
} // namespace kinetra::overlay
