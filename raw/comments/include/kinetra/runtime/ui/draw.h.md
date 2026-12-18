# Comments of include/kinetra/runtime/ui/draw.h

Raw material, not published: the comments removed from `include/kinetra/runtime/ui/draw.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The drawing of the UI kit (SMB-M87/Kinetra-Lab#701): a Theme's frames, icons and text in
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 3

````cpp
// logical screen pixels. With text_width(), these are the only calls that turn a Theme into
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 4

````cpp
// pixels, so a new look (the user's style pick) changes the Theme and, at most, this file.
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 17

````cpp
/// The theme Kinetra's own overlays draw in: the settings overlay, the debug menu, the
````

Before: `inline const Theme &overlay_theme(const Runtime &runtime) {`

## Line 18

````cpp
/// inspector, the help panel, the error view, the launcher and overlay_style.h's panels. The
````

Before: `inline const Theme &overlay_theme(const Runtime &runtime) {`

## Line 19

````cpp
/// one place that decides whether they follow the application's look (Runtime::theme()) or
````

Before: `inline const Theme &overlay_theme(const Runtime &runtime) {`

## Line 20

````cpp
/// keep Kinetra's own; for now they follow it, so one screen has one look (SMB-M87/Kinetra#220).
````

Before: `inline const Theme &overlay_theme(const Runtime &runtime) {`

## Line 25

````cpp
/// How draw_frame() fills and edges a rectangle. Sizes are panel pixels, which draw_frame()
````

Before: `struct FrameStyle {`

## Line 26

````cpp
/// multiplies by its scale. Transparent colors draw nothing of that part.
````

Before: `struct FrameStyle {`

## Line 29

````cpp
/// An outline drawn inside the rectangle, at least one screen pixel wide when drawn.
````

Before: `Color border{0, 0, 0, 0};`

## Line 32

````cpp
/// Corner radius; zero draws square corners, pixel for pixel as the overlays did before
````

Before: `float radius{0};`

## Line 33

````cpp
/// the kit (overlay::draw_rectangle() and overlay::draw_outline()).
````

Before: `float radius{0};`

## Line 35

````cpp
/// A copy of the shape under it, moved by `shadow_offset` and fading out over
````

Before: `Color shadow{0, 0, 0, 0};`

## Line 36

````cpp
/// `shadow_blur` (half inside its edge, half outside).
````

Before: `Color shadow{0, 0, 0, 0};`

## Line 42

````cpp
/// The frame of a panel in `theme`: its surface, border, corner radius and shadow.
````

Before: `constexpr FrameStyle panel_frame(const Theme &theme) {`

## Line 49

````cpp
/// The frame of a control in `theme`, such as a button: lit is the look under the pointer. A
````

Before: `constexpr FrameStyle control_frame(const Theme &theme, bool lit) {`

## Line 50

````cpp
/// control has the panel's corners but no shadow.
````

Before: `constexpr FrameStyle control_frame(const Theme &theme, bool lit) {`

## Line 56

````cpp
/// Corner radius of a fill inside a frame of `theme`, within its border: the corner radius less
````

Before: `constexpr float inner_radius(const Theme &theme) {`

## Line 57

````cpp
/// the border width, so a title bar, a band or a slider's fill follows the border's inner curve
````

Before: `constexpr float inner_radius(const Theme &theme) {`

## Line 58

````cpp
/// instead of painting over it.
````

Before: `constexpr float inner_radius(const Theme &theme) {`

## Line 63

````cpp
/// Fills `rect` (logical screen pixels) in `color` with its top corners rounded by `radius` (panel pixels)
````

Before: `void draw_top_rounded(Runtime &runtime, Rect rect, Color color, float radius, float scale);`

## Line 64

````cpp
/// and its bottom corners square: the title bar or header at the top of a rounded frame. Edges
````

Before: `void draw_top_rounded(Runtime &runtime, Rect rect, Color color, float radius, float scale);`

## Line 65

````cpp
/// snap to whole pixels as draw_frame()'s do; a radius that rounds to zero fills it square.
````

Before: `void draw_top_rounded(Runtime &runtime, Rect rect, Color color, float radius, float scale);`

## Line 68

````cpp
/// Draws `rect` (logical screen pixels) in `style`, with `scale` screen pixels per panel pixel:
````

Before: `void draw_frame(Runtime &runtime, Rect rect, const FrameStyle &style, float scale);`

## Line 69

````cpp
/// shadow first, then the border, then the fill inside it. Edges snap to whole pixels, as
````

Before: `void draw_frame(Runtime &runtime, Rect rect, const FrameStyle &style, float scale);`

## Line 70

````cpp
/// overlay::draw_rectangle()'s do; a rectangle that snaps to nothing draws nothing.
````

Before: `void draw_frame(Runtime &runtime, Rect rect, const FrameStyle &style, float scale);`

## Line 73

````cpp
/// Draws `which` from `theme`'s icon set with its top-left corner at `corner` (snapped to a
````

Before: `inline void draw_icon(Runtime &runtime, const Theme &theme, Icon which, Vec2 corner, float scale,`

## Line 74

````cpp
/// whole pixel), every icon pixel a square of `scale` screen pixels: 5 × 7 icon pixels in all.
````

Before: `inline void draw_icon(Runtime &runtime, const Theme &theme, Icon which, Vec2 corner, float scale,`

## Line 80

````cpp
/// Width of `text` in `role` with `theme`'s font, in panel pixels at scale 1. Lay text out with
````

Before: `constexpr float text_width(const Theme &theme, TextRole role, std::string_view text) {`

## Line 81

````cpp
/// this, never by counting characters: the UI font is proportional.
````

Before: `constexpr float text_width(const Theme &theme, TextRole role, std::string_view text) {`

## Line 87

````cpp
/// Width of `text` in `role` as draw_text() below draws it on `runtime`, in panel pixels at
````

Before: `inline float drawn_text_width(Runtime &runtime, const Theme &theme, TextRole role, std::string_view text) {`

## Line 88

````cpp
/// scale 1: text_width() above, except that the theme's UI font measures as the bitmap font
````

Before: `inline float drawn_text_width(Runtime &runtime, const Theme &theme, TextRole role, std::string_view text) {`

## Line 89

````cpp
/// when the context falls back to it (kinetra::drawn_text_width()). Measure with it where text
````

Before: `inline float drawn_text_width(Runtime &runtime, const Theme &theme, TextRole role, std::string_view text) {`

## Line 90

````cpp
/// is aligned to a right edge or centered, so fallback text ends where the layout expects.
````

Before: `inline float drawn_text_width(Runtime &runtime, const Theme &theme, TextRole role, std::string_view text) {`

## Line 97

````cpp
/// Height of a capital letter in `role`, in panel pixels at scale 1: the height a row reserves
````

Before: `constexpr float text_height(const Theme &theme, TextRole role) {`

## Line 98

````cpp
/// for one line of text, without descenders.
````

Before: `constexpr float text_height(const Theme &theme, TextRole role) {`

## Line 103

````cpp
/// Draws `text` in `role`'s size and `color` with `theme`'s font, its top-left corner at
````

Before: `inline void draw_text(Runtime &runtime, const Theme &theme, TextRole role, std::string_view text, Vec2 origin,`

## Line 104

````cpp
/// `origin` (snapped to a whole pixel), `scale` screen pixels per panel pixel.
````

Before: `inline void draw_text(Runtime &runtime, const Theme &theme, TextRole role, std::string_view text, Vec2 origin,`

## Line 115

````cpp
/// Draws `text` as draw_text() above, in `role`'s own color.
````

Before: `inline void draw_text(Runtime &runtime, const Theme &theme, TextRole role, std::string_view text, Vec2 origin,`

## Line 121

````cpp
/// A panel of the overlays (settings, debug menu, inspector): `rect` in `theme`'s panel frame,
````

Before: `void draw_titled_panel(Runtime &runtime, const Theme &theme, Rect rect, float title_height,`

## Line 122

````cpp
/// a title bar `title_height` screen pixels high with `title` at its left and the dimmer `hint`
````

Before: `void draw_titled_panel(Runtime &runtime, const Theme &theme, Rect rect, float title_height,`

## Line 123

````cpp
/// at its right, both `theme.metrics.padding` from the edges. The border is drawn last, over
````

Before: `void draw_titled_panel(Runtime &runtime, const Theme &theme, Rect rect, float title_height,`

## Line 124

````cpp
/// the title bar, as a panel's outline.
````

Before: `void draw_titled_panel(Runtime &runtime, const Theme &theme, Rect rect, float title_height,`

## Line 127

````cpp
/// A small square control showing `sign`, a 5 × 7 bitmap, in its middle: the accent color with
````

Before: `void draw_sign_button(Runtime &runtime, const Theme &theme, Rect rect, const IconBitmap &sign, float scale,`

## Line 128

````cpp
/// the sign in the surface color when `lit` (under the pointer), a plain button otherwise.
````

Before: `void draw_sign_button(Runtime &runtime, const Theme &theme, Rect rect, const IconBitmap &sign, float scale,`

## Line 131

````cpp
/// A control with `text` in its middle, in `theme`'s control frame; `lit` is the look under the
````

Before: `void draw_text_button(Runtime &runtime, const Theme &theme, Rect rect, std::string_view text, float scale,`

## Line 132

````cpp
/// pointer.
````

Before: `void draw_text_button(Runtime &runtime, const Theme &theme, Rect rect, std::string_view text, float scale,`

## Line 135

````cpp
/// A control with `icon` in its middle, in `theme`'s control frame, as draw_text_button() draws
````

Before: `void draw_icon_button(Runtime &runtime, const Theme &theme, Rect rect, Icon icon, float scale, bool lit);`

## Line 136

````cpp
/// text; `lit` is the look under the pointer.
````

Before: `void draw_icon_button(Runtime &runtime, const Theme &theme, Rect rect, Icon icon, float scale, bool lit);`

## Line 138

````cpp
/// draw_text_button() with `icon` before `text`, `theme.metrics.gap` apart, the two centered
````

Before: `void draw_icon_text_button(Runtime &runtime, const Theme &theme, Rect rect, Icon icon, std::string_view text,`

## Line 139

````cpp
/// together: the toolbar's settings button with its gear.
````

Before: `void draw_icon_text_button(Runtime &runtime, const Theme &theme, Rect rect, Icon icon, std::string_view text,`

## Line 142

````cpp
// namespace kinetra::ui
````
