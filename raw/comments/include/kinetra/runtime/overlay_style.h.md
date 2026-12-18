# Comments of include/kinetra/runtime/overlay_style.h

Raw material, not published: the comments removed from `include/kinetra/runtime/overlay_style.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The overlays' style before the UI kit, kept as thin aliases of the kit's default theme
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 3

````cpp
// (view/ui/theme.h) and panel pieces (runtime/ui/draw.h) for code outside Kinetra that still
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 4

````cpp
// draws with them. Kinetra's own overlays draw through the kit with a ui::Theme, so since the
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 5

````cpp
// style pick ("Calm": rounded corners and a shadow) a panel built from draw_rectangle() and
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 6

````cpp
// draw_outline() no longer matches a kit panel; build panels with overlay::draw_panel() or
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 7

````cpp
// ui::draw_frame() instead. The colors and glyphs below are the default theme's constants;
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 8

````cpp
// the panels and buttons draw in ui::overlay_theme(), so they follow Runtime::set_theme().
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 19

````cpp
/// Panel body and title bar.
````

Before: `inline constexpr Color panel_color = ui::default_theme().colors.surface,`

## Line 22

````cpp
/// Panel outline, and the line that sets rows apart.
````

Before: `inline constexpr Color border_color = ui::default_theme().colors.border,`

## Line 25

````cpp
/// Background of the row under the pointer, and of a section heading.
````

Before: `inline constexpr Color band_color = ui::default_theme().colors.band,`

## Line 28

````cpp
/// Row text, text of the row or button under the pointer and of headings, and text that
````

Before: `inline constexpr Color text_color = ui::default_theme().colors.text,`

## Line 29

````cpp
/// cannot be clicked.
````

Before: `inline constexpr Color text_color = ui::default_theme().colors.text,`

## Line 33

````cpp
/// The button under the pointer, a value, and a mark that is on.
````

Before: `inline constexpr Color accent_color = ui::default_theme().colors.accent,`

## Line 37

````cpp
/// Background of a button that is not under the pointer.
````

Before: `inline constexpr Color button_color = ui::default_theme().colors.button;`

## Line 40

````cpp
/// State marks in the bitmap font's cell: a group that is closed or open, a check box and
````

Before: `inline constexpr Glyph arrow_closed = ui::default_theme().icon(ui::Icon::fold_closed),`

## Line 41

````cpp
/// a radio mark, each off and on.
````

Before: `inline constexpr Glyph arrow_closed = ui::default_theme().icon(ui::Icon::fold_closed),`

## Line 49

````cpp
/// `point` moved to the nearest whole pixel. Text and marks start on whole pixels, so a font
````

Before: `inline Vec2 snapped(Vec2 point) {`

## Line 50

````cpp
/// pixel never has an edge on a pixel center, where it would be drawn or not by chance.
````

Before: `inline Vec2 snapped(Vec2 point) {`

## Line 55

````cpp
/// Filled rectangle in logical screen pixels, from its top-left corner. Edges are rounded to
````

Before: `inline void draw_rectangle(Runtime &runtime, Vec2 corner, Vec2 size, Color color) {`

## Line 56

````cpp
/// whole pixels, so neighboring pieces meet without a seam; a rectangle that rounds to
````

Before: `inline void draw_rectangle(Runtime &runtime, Vec2 corner, Vec2 size, Color color) {`

## Line 57

````cpp
/// nothing is not drawn.
````

Before: `inline void draw_rectangle(Runtime &runtime, Vec2 corner, Vec2 size, Color color) {`

## Line 67

````cpp
/// Outline of a rectangle, drawn inside it, `thickness` screen pixels wide and at least one.
````

Before: `inline void draw_outline(Runtime &runtime, Vec2 corner, Vec2 size, float thickness, Color color) {`

## Line 76

````cpp
/// A panel: body, a title bar of `title_height` with `title` at its left and the dimmer
````

Before: `inline void draw_panel(Runtime &runtime, Vec2 corner, Vec2 size, float title_height, std::string_view title,`

## Line 77

````cpp
/// `hint` at its right, and an outline. Positions and sizes are screen pixels; `scale` is
````

Before: `inline void draw_panel(Runtime &runtime, Vec2 corner, Vec2 size, float title_height, std::string_view title,`

## Line 78

````cpp
/// the screen pixels per font pixel of the text, which sits `scale` × 6 from the edges. The
````

Before: `inline void draw_panel(Runtime &runtime, Vec2 corner, Vec2 size, float title_height, std::string_view title,`

## Line 79

````cpp
/// ui::draw_titled_panel() in ui::overlay_theme().
````

Before: `inline void draw_panel(Runtime &runtime, Vec2 corner, Vec2 size, float title_height, std::string_view title,`

## Line 85

````cpp
/// A small button showing `sign`, a character of the bitmap font, centered in a box of
````

Before: `inline void draw_sign_button(Runtime &runtime, Vec2 corner, Vec2 size, char sign, float scale, bool lit) {`

## Line 86

````cpp
/// `size` screen pixels; `lit` draws it as the button under the pointer. ui::draw_sign_button()
````

Before: `inline void draw_sign_button(Runtime &runtime, Vec2 corner, Vec2 size, char sign, float scale, bool lit) {`

## Line 87

````cpp
/// in ui::overlay_theme().
````

Before: `inline void draw_sign_button(Runtime &runtime, Vec2 corner, Vec2 size, char sign, float scale, bool lit) {`

## Line 91

````cpp
/// A button with centered text and an outline, in a box of `size` screen pixels; `lit` draws
````

Before: `inline void draw_text_button(Runtime &runtime, Vec2 corner, Vec2 size, std::string_view text, float scale,`

## Line 92

````cpp
/// it as the button under the pointer. ui::draw_text_button() in ui::overlay_theme().
````

Before: `inline void draw_text_button(Runtime &runtime, Vec2 corner, Vec2 size, std::string_view text, float scale,`

## Line 97

````cpp
// namespace kinetra::overlay
````
