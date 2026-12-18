# Comments of include/kinetra/view/ui/theme.h

Raw material, not published: the comments removed from `include/kinetra/view/ui/theme.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The look of the UI kit (SMB-M87/Kinetra-Lab#701) as one value: colors by role, sizes, text
````

Before: `#include <kinetra/view/accessibility.h>`

## Line 3

````cpp
// styles, the font and the icons. Widgets read only roles and metrics from a Theme, never a
````

Before: `#include <kinetra/view/accessibility.h>`

## Line 4

````cpp
// color or a size of their own, so a new look is a new Theme and no widget changes.
````

Before: `#include <kinetra/view/accessibility.h>`

## Line 5

````cpp
//
````

Before: `#include <kinetra/view/accessibility.h>`

## Line 6

````cpp
// Where the style plugs in: the values of default_theme(), its icon set, its font and text
````

Before: `#include <kinetra/view/accessibility.h>`

## Line 7

````cpp
// sizes, and the two drawing calls of runtime/ui/draw.h (draw_frame() and draw_icon()), the
````

Before: `#include <kinetra/view/accessibility.h>`

## Line 8

````cpp
// only code that turns these numbers into triangles. The user picked the look, style "Calm",
````

Before: `#include <kinetra/view/accessibility.h>`

## Line 9

````cpp
// from three style screenshots (SMB-M87/Kinetra-Lab#745); a new pick changes default_theme() alone.
````

Before: `#include <kinetra/view/accessibility.h>`

## Line 19

````cpp
/// What a piece of text is, which picks its size and color in a Theme.
````

Before: `enum class TextRole {`

## Line 21

````cpp
/// Row labels and running text.
````

Before: `body,`

## Line 23

````cpp
/// Secondary text: hints, units, a key beside its action.
````

Before: `small,`

## Line 25

````cpp
/// A section heading or a panel's title.
````

Before: `heading,`

## Line 27

````cpp
/// The largest text of a screen, such as the launcher's name.
````

Before: `title,`

## Line 30

````cpp
/// Number of TextRole values.
````

Before: `inline constexpr std::size_t text_role_count = 4;`

## Line 33

````cpp
/// Which font draws a Theme's text.
````

Before: `enum class FontStyle {`

## Line 35

````cpp
/// The UI font: Nunito's distance field (runtime/font.h).
````

Before: `ui,`

## Line 37

````cpp
/// The built-in 5x7 bitmap font, for a pixel look.
````

Before: `pixel,`

## Line 41

````cpp
/// The small marks the kit draws, each a 5x7 bitmap in a Theme's icon set.
````

Before: `enum class Icon {`

## Line 51

````cpp
/// The toolbar's settings button.
````

Before: `gear,`

## Line 53

````cpp
/// The time controls (runtime/ui/time_controls.h): pause, play and one tick.
````

Before: `pause,`

## Line 58

````cpp
/// Number of Icon values.
````

Before: `inline constexpr std::size_t icon_count = 12;`

## Line 61

````cpp
/// One icon: seven rows of five pixels, top row first, bit 4 the left column; the layout of
````

Before: `using IconBitmap = std::array<unsigned char, 7>;`

## Line 62

````cpp
/// the bitmap font's Glyph (runtime/bitmap_text.h), so either can draw the other.
````

Before: `using IconBitmap = std::array<unsigned char, 7>;`

## Line 65

````cpp
/// Colors by what they are for. Every widget picks from these roles.
````

Before: `struct Palette {`

## Line 67

````cpp
/// A panel's body, and its title bar.
````

Before: `Color surface{}, title_bar{};`

## Line 69

````cpp
/// A panel's outline, and the line that sets rows apart.
````

Before: `Color border{}, rule{};`

## Line 71

````cpp
/// The row under the pointer, and a section heading's background.
````

Before: `Color band{}, section{};`

## Line 73

````cpp
/// Text, text that stands out (under the pointer, headings), and text that cannot be used.
````

Before: `Color text{}, bright{}, dim{};`

## Line 75

````cpp
/// The control under the pointer, a value, and a mark that is on.
````

Before: `Color accent{}, value{}, on{};`

## Line 77

````cpp
/// A control's background when the pointer is elsewhere.
````

Before: `Color button{};`

## Line 79

````cpp
/// Something to watch, and something wrong.
````

Before: `Color warning{}, danger{};`

## Line 81

````cpp
/// Colors of the things a legend tells apart, in order: one color per concept, the same in
````

Before: `std::array<Color, 8> categories{};`

## Line 82

````cpp
/// every lab that shows it.
````

Before: `std::array<Color, 8> categories{};`

## Line 86

````cpp
/// Sizes in panel pixels, which a widget multiplies by its scale (screen pixels per panel
````

Before: `struct Metrics {`

## Line 87

````cpp
/// pixel), and the shadow under a panel.
````

Before: `struct Metrics {`

## Line 89

````cpp
/// Radius of a panel's and a button's corners; zero is square.
````

Before: `float corner_radius{0};`

## Line 91

````cpp
/// Width of a panel's outline; zero draws none.
````

Before: `float border_width{1};`

## Line 93

````cpp
/// Space between a panel's edge and its content.
````

Before: `float padding{6};`

## Line 95

````cpp
/// Space between neighboring widgets.
````

Before: `float gap{4};`

## Line 97

````cpp
/// Height of one row of a list or a menu.
````

Before: `float row_height{14};`

## Line 99

````cpp
/// The shadow: its color (transparent draws none), its offset from the panel and how many
````

Before: `Color shadow{0, 0, 0, 0};`

## Line 100

````cpp
/// panel pixels it takes to fade out.
````

Before: `Color shadow{0, 0, 0, 0};`

## Line 106

````cpp
/// How much the look may move: what screen shake, flashes and transitions read (SMB-M87/Kinetra#220
````

Before: `struct Motion {`

## Line 107

````cpp
/// brings them), so that calm mode (Accessibility::calm) switches them off in one place.
````

Before: `struct Motion {`

## Line 109

````cpp
/// Factor on every screen shake's amplitude; zero shakes nothing.
````

Before: `float shake_scale{1};`

## Line 111

````cpp
/// Whether anything may flash: a hit, a pickup or a surprise, a light that flickers, and any
````

Before: `bool flashes{true};`

## Line 112

````cpp
/// change that repeats more than calm_flashes_per_second times a second, and every full-screen
````

Before: `bool flashes{true};`

## Line 113

````cpp
/// flash (view/accessibility.h). When false, the effect shows as a steady mark instead (an
````

Before: `bool flashes{true};`

## Line 114

````cpp
/// outline, a tint that holds).
````

Before: `bool flashes{true};`

## Line 116

````cpp
/// Factor on the length of every transition (a panel sliding in, a card fading); zero ends
````

Before: `float transition_scale{1};`

## Line 117

````cpp
/// each at once.
````

Before: `float transition_scale{1};`

## Line 121

````cpp
/// The motion of calm mode: no shake, no flashes, transitions end at once.
````

Before: `inline constexpr Motion calm_motion{0, false, 0};`

## Line 124

````cpp
/// The size and color of one TextRole. `size` is font pixels per panel pixel, so a capital
````

Before: `struct TextStyle {`

## Line 125

````cpp
/// stands 7 × `size` panel pixels tall (runtime/font.h's cap height).
````

Before: `struct TextStyle {`

## Line 131

````cpp
/// The whole look. A plain value: copy it to change a part, and pass it to every widget call.
````

Before: `struct Theme {`

## Line 132

````cpp
/// An application may hand the kit a theme of its own (#220: a pixel font and pixel icons for
````

Before: `struct Theme {`

## Line 133

````cpp
/// Dotio, for example).
````

Before: `struct Theme {`

## Line 137

````cpp
/// Indexed by TextRole.
````

Before: `std::array<TextStyle, text_role_count> text{};`

## Line 140

````cpp
/// Indexed by Icon.
````

Before: `std::array<IconBitmap, icon_count> icons{};`

## Line 148

````cpp
/// The kit's look: style 1 "Calm", which the user picked on 2026-12-10 from the mockups of
````

Before: `constexpr Theme default_theme() {`

## Line 149

````cpp
/// SMB-M87/Kinetra-Lab#745. Muted blue-grey panels, slightly see-through, with rounded corners
````

Before: `constexpr Theme default_theme() {`

## Line 150

````cpp
/// and a soft shadow. runtime/overlay_style.h reads its constants from here, so the overlays
````

Before: `constexpr Theme default_theme() {`

## Line 151

````cpp
/// share the look.
````

Before: `constexpr Theme default_theme() {`

## Line 170

````cpp
// Eight hues far apart in tone as well as hue, so a legend stays readable for the common
````

Before: `c.categories = {{{0.90f, 0.62f, 0.00f},`

## Line 171

````cpp
// forms of color blindness: the Okabe-Ito set, with its black made a pale cyan to show on a
````

Before: `c.categories = {{{0.90f, 0.62f, 0.00f},`

## Line 172

````cpp
// dark panel (grey merged with purple and green for protans and deutans; #501's check,
````

Before: `c.categories = {{{0.90f, 0.62f, 0.00f},`

## Line 173

````cpp
// view/color_vision.h, keeps every pair apart).
````

Before: `c.categories = {{{0.90f, 0.62f, 0.00f},`

## Line 191

````cpp
// Size and color per TextRole: body, small, heading, title.
````

Before: `theme.text = {{{1, c.text}, {0.85f, c.dim}, {1.1f, c.bright}, {2, c.bright}}};`

## Line 208

````cpp
/// `theme` as the player's settings want it: with calm_motion under calm mode, unchanged
````

Before: `constexpr Theme theme_for(const Accessibility &settings, Theme theme = default_theme()) {`

## Line 209

````cpp
/// otherwise. Applications draw with theme_for(their Accessibility) instead of default_theme().
````

Before: `constexpr Theme theme_for(const Accessibility &settings, Theme theme = default_theme()) {`

## Line 216

````cpp
// namespace kinetra::ui
````
