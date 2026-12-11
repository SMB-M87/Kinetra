#pragma once
// The overlays' style before the UI kit, kept as thin aliases of the kit's default theme
// (view/ui/theme.h) and panel pieces (runtime/ui/draw.h) for code outside Kinetra that still
// draws with them. Kinetra's own overlays draw through the kit with a ui::Theme, so since the
// style pick ("Calm": rounded corners and a shadow) a panel built from draw_rectangle() and
// draw_outline() no longer matches a kit panel; build panels with overlay::draw_panel() or
// ui::draw_frame() instead. The colors and glyphs below are the default theme's constants;
// the panels and buttons draw in ui::overlay_theme(), so they follow Runtime::set_theme().

#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/view/ui/theme.h>

#include <algorithm>
#include <cmath>
#include <string_view>

namespace kinetra::overlay {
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
/// the screen pixels per font pixel of the text, which sits `scale` × 6 from the edges. The
/// ui::draw_titled_panel() in ui::overlay_theme().
inline void draw_panel(Runtime &runtime, Vec2 corner, Vec2 size, float title_height, std::string_view title,
                       std::string_view hint, float scale) {
    ui::draw_titled_panel(runtime, ui::overlay_theme(runtime), {corner, size}, title_height, title, hint,
                          scale);
}
/// A small button showing `sign`, a character of the bitmap font, centered in a box of
/// `size` screen pixels; `lit` draws it as the button under the pointer. ui::draw_sign_button()
/// in ui::overlay_theme().
inline void draw_sign_button(Runtime &runtime, Vec2 corner, Vec2 size, char sign, float scale, bool lit) {
    ui::draw_sign_button(runtime, ui::overlay_theme(runtime), {corner, size}, glyph(sign), scale, lit);
}
/// A button with centered text and an outline, in a box of `size` screen pixels; `lit` draws
/// it as the button under the pointer. ui::draw_text_button() in ui::overlay_theme().
inline void draw_text_button(Runtime &runtime, Vec2 corner, Vec2 size, std::string_view text, float scale,
                             bool lit) {
    ui::draw_text_button(runtime, ui::overlay_theme(runtime), {corner, size}, text, scale, lit);
}
} // namespace kinetra::overlay
