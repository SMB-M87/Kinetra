#pragma once
// The drawing of the UI kit (SMB-M87/Kinetra-Lab#701): a Theme's frames, icons and text in
// logical screen pixels. With text_width(), these are the only calls that turn a Theme into
// pixels, so a new look (the user's style pick) changes the Theme and, at most, this file.

#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/view/ui/layout.h>
#include <kinetra/view/ui/theme.h>

#include <algorithm>
#include <cmath>
#include <string_view>

namespace kinetra::ui {

/// The theme Kinetra's own overlays draw in: the settings overlay, the debug menu, the
/// inspector, the help panel, the error view, the launcher and overlay_style.h's panels. The
/// one place that decides whether they follow the application's look (Runtime::theme()) or
/// keep Kinetra's own; for now they follow it, so one screen has one look (SMB-M87/Kinetra#220).
inline const Theme &overlay_theme(const Runtime &runtime) {
    return runtime.theme();
}

/// How draw_frame() fills and edges a rectangle. Sizes are panel pixels, which draw_frame()
/// multiplies by its scale. Transparent colors draw nothing of that part.
struct FrameStyle {
    Color fill{};
    /// An outline drawn inside the rectangle, at least one screen pixel wide when drawn.
    Color border{0, 0, 0, 0};
    float border_width{0};
    /// Corner radius; zero draws square corners, pixel for pixel as the overlays did before
    /// the kit (overlay::draw_rectangle() and overlay::draw_outline()).
    float radius{0};
    /// A copy of the shape under it, moved by `shadow_offset` and fading out over
    /// `shadow_blur` (half inside its edge, half outside).
    Color shadow{0, 0, 0, 0};
    Vec2 shadow_offset{};
    float shadow_blur{0};
};

/// The frame of a panel in `theme`: its surface, border, corner radius and shadow.
constexpr FrameStyle panel_frame(const Theme &theme) {
    const auto &m = theme.metrics;
    return {theme.colors.surface, theme.colors.border, m.border_width, m.corner_radius, m.shadow,
            m.shadow_offset,      m.shadow_blur};
}

/// The frame of a control in `theme`, such as a button: lit is the look under the pointer. A
/// control has the panel's corners but no shadow.
constexpr FrameStyle control_frame(const Theme &theme, bool lit) {
    return {lit ? theme.colors.band : theme.colors.button, lit ? theme.colors.accent : theme.colors.border,
            theme.metrics.border_width, theme.metrics.corner_radius};
}

/// Corner radius of a fill inside a frame of `theme`, within its border: the corner radius less
/// the border width, so a title bar, a band or a slider's fill follows the border's inner curve
/// instead of painting over it.
constexpr float inner_radius(const Theme &theme) {
    return std::max(0.f, theme.metrics.corner_radius - theme.metrics.border_width);
}

/// Fills `rect` (logical screen pixels) in `color` with its top corners rounded by `radius` (panel pixels)
/// and its bottom corners square: the title bar or header at the top of a rounded frame. Edges
/// snap to whole pixels as draw_frame()'s do; a radius that rounds to zero fills it square.
void draw_top_rounded(Runtime &runtime, Rect rect, Color color, float radius, float scale);

/// Draws `rect` (logical screen pixels) in `style`, with `scale` screen pixels per panel pixel:
/// shadow first, then the border, then the fill inside it. Edges snap to whole pixels, as
/// overlay::draw_rectangle()'s do; a rectangle that snaps to nothing draws nothing.
void draw_frame(Runtime &runtime, Rect rect, const FrameStyle &style, float scale);

/// Draws `which` from `theme`'s icon set with its top-left corner at `corner` (snapped to a
/// whole pixel), every icon pixel a square of `scale` screen pixels: 5 × 7 icon pixels in all.
inline void draw_icon(Runtime &runtime, const Theme &theme, Icon which, Vec2 corner, float scale,
                      Color color) {
    draw_glyph(runtime, theme.icon(which), {std::round(corner.x), std::round(corner.y)}, scale, color);
}

/// Width of `text` in `role` with `theme`'s font, in panel pixels at scale 1. Lay text out with
/// this, never by counting characters: the UI font is proportional.
constexpr float text_width(const Theme &theme, TextRole role, std::string_view text) {
    const float width = theme.font == FontStyle::pixel ? bitmap_text_width(text) : kinetra::text_width(text);
    return width * theme.style(role).size;
}

/// Width of `text` in `role` as draw_text() below draws it on `runtime`, in panel pixels at
/// scale 1: text_width() above, except that the theme's UI font measures as the bitmap font
/// when the context falls back to it (kinetra::drawn_text_width()). Measure with it where text
/// is aligned to a right edge or centered, so fallback text ends where the layout expects.
inline float drawn_text_width(Runtime &runtime, const Theme &theme, TextRole role, std::string_view text) {
    const float width =
        theme.font == FontStyle::pixel ? bitmap_text_width(text) : kinetra::drawn_text_width(runtime, text);
    return width * theme.style(role).size;
}

/// Height of a capital letter in `role`, in panel pixels at scale 1: the height a row reserves
/// for one line of text, without descenders.
constexpr float text_height(const Theme &theme, TextRole role) {
    return font::cap_height * theme.style(role).size;
}

/// Draws `text` in `role`'s size and `color` with `theme`'s font, its top-left corner at
/// `origin` (snapped to a whole pixel), `scale` screen pixels per panel pixel.
inline void draw_text(Runtime &runtime, const Theme &theme, TextRole role, std::string_view text, Vec2 origin,
                      float scale, Color color) {
    const Vec2 at{std::round(origin.x), std::round(origin.y)};
    const float size = scale * theme.style(role).size;
    if (theme.font == FontStyle::pixel)
        draw_bitmap_text(runtime, text, at, size, color);
    else
        kinetra::draw_text(runtime, text, at, size, color);
}

/// Draws `text` as draw_text() above, in `role`'s own color.
inline void draw_text(Runtime &runtime, const Theme &theme, TextRole role, std::string_view text, Vec2 origin,
                      float scale) {
    draw_text(runtime, theme, role, text, origin, scale, theme.style(role).color);
}

/// A panel of the overlays (settings, debug menu, inspector): `rect` in `theme`'s panel frame,
/// a title bar `title_height` screen pixels high with `title` at its left and the dimmer `hint`
/// at its right, both `theme.metrics.padding` from the edges. The border is drawn last, over
/// the title bar, as a panel's outline.
void draw_titled_panel(Runtime &runtime, const Theme &theme, Rect rect, float title_height,
                       std::string_view title, std::string_view hint, float scale);
/// A small square control showing `sign`, a 5 × 7 bitmap, in its middle: the accent color with
/// the sign in the surface color when `lit` (under the pointer), a plain button otherwise.
void draw_sign_button(Runtime &runtime, const Theme &theme, Rect rect, const IconBitmap &sign, float scale,
                      bool lit);
/// A control with `text` in its middle, in `theme`'s control frame; `lit` is the look under the
/// pointer.
void draw_text_button(Runtime &runtime, const Theme &theme, Rect rect, std::string_view text, float scale,
                      bool lit);
/// A control with `icon` in its middle, in `theme`'s control frame, as draw_text_button() draws
/// text; `lit` is the look under the pointer.
void draw_icon_button(Runtime &runtime, const Theme &theme, Rect rect, Icon icon, float scale, bool lit);
/// draw_text_button() with `icon` before `text`, `theme.metrics.gap` apart, the two centered
/// together: the toolbar's settings button with its gear.
void draw_icon_text_button(Runtime &runtime, const Theme &theme, Rect rect, Icon icon, std::string_view text,
                           float scale, bool lit);
} // namespace kinetra::ui
