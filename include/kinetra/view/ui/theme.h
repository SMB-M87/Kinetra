#pragma once
// The look of the UI kit (SMB-M87/Kinetra-Lab#701) as one value: colors by role, sizes, text
// styles, the font and the icons. Widgets read only roles and metrics from a Theme, never a
// color or a size of their own, so a new look is a new Theme and no widget changes.
//
// Where the style plugs in: the values of default_theme(), its icon set, its font and text
// sizes, and the two drawing calls of runtime/ui/draw.h (draw_frame() and draw_icon()), the
// only code that turns these numbers into triangles. The user picks the look from three style
// screenshots (#220's look step); that pick changes default_theme() alone.

#include <kinetra/view/input.h>

#include <array>
#include <cstddef>

namespace kinetra::ui {

/// What a piece of text is, which picks its size and color in a Theme.
enum class TextRole {
    /// Row labels and running text.
    body,
    /// Secondary text: hints, units, a key beside its action.
    small,
    /// A section heading or a panel's title.
    heading,
    /// The largest text of a screen, such as the launcher's name.
    title,
};
/// Number of TextRole values.
inline constexpr std::size_t text_role_count = 4;

/// Which font draws a Theme's text.
enum class FontStyle {
    /// The UI font: Nunito's distance field (runtime/font.h).
    ui,
    /// The built-in 5x7 bitmap font, for a pixel look.
    pixel,
};

/// The small marks the kit draws, each a 5x7 bitmap in a Theme's icon set.
enum class Icon {
    fold_closed,
    fold_open,
    check_off,
    check_on,
    radio_off,
    radio_on,
    close,
    help,
};
/// Number of Icon values.
inline constexpr std::size_t icon_count = 8;

/// One icon: seven rows of five pixels, top row first, bit 4 the left column; the layout of
/// the bitmap font's Glyph (runtime/bitmap_text.h), so either can draw the other.
using IconBitmap = std::array<unsigned char, 7>;

/// Colors by what they are for. Every widget picks from these roles.
struct Palette {
    /// A panel's body, and its title bar.
    Color surface{}, title_bar{};
    /// A panel's outline, and the line that sets rows apart.
    Color border{}, rule{};
    /// The row under the pointer, and a section heading's background.
    Color band{}, section{};
    /// Text, text that stands out (under the pointer, headings), and text that cannot be used.
    Color text{}, bright{}, dim{};
    /// The control under the pointer, a value, and a mark that is on.
    Color accent{}, value{}, on{};
    /// A control's background when the pointer is elsewhere.
    Color button{};
    /// Something to watch, and something wrong.
    Color warning{}, danger{};
    /// Colors of the things a legend tells apart, in order: one color per concept, the same in
    /// every lab that shows it.
    std::array<Color, 8> categories{};
};

/// Sizes in panel pixels, which a widget multiplies by its scale (screen pixels per panel
/// pixel), and the shadow under a panel.
struct Metrics {
    /// Radius of a panel's and a button's corners; zero is square.
    float corner_radius{0};
    /// Width of a panel's outline; zero draws none.
    float border_width{1};
    /// Space between a panel's edge and its content.
    float padding{6};
    /// Space between neighboring widgets.
    float gap{4};
    /// Height of one row of a list or a menu.
    float row_height{14};
    /// The shadow: its color (transparent draws none), its offset from the panel and how many
    /// panel pixels it takes to fade out.
    Color shadow{0, 0, 0, 0};
    Vec2 shadow_offset{0, 0};
    float shadow_blur{0};
};

/// The size and color of one TextRole. `size` is font pixels per panel pixel, so a capital
/// stands 7 × `size` panel pixels tall (runtime/font.h's cap height).
struct TextStyle {
    float size{1};
    Color color{};
};

/// The whole look. A plain value: copy it to change a part, and pass it to every widget call.
/// An application may hand the kit a theme of its own (#220: a pixel font and pixel icons for
/// Dotio, for example).
struct Theme {
    Palette colors{};
    Metrics metrics{};
    /// Indexed by TextRole.
    std::array<TextStyle, text_role_count> text{};
    FontStyle font{FontStyle::ui};
    /// Indexed by Icon.
    std::array<IconBitmap, icon_count> icons{};

    constexpr const TextStyle &style(TextRole role) const { return text[static_cast<std::size_t>(role)]; }
    constexpr const IconBitmap &icon(Icon which) const { return icons[static_cast<std::size_t>(which)]; }
};

/// The neutral look the kit starts with: the colors and marks the overlays drew before the kit
/// (runtime/overlay_style.h reads its constants from here), square corners and no shadow, so
/// moving a panel onto the kit changes no pixel by itself. The user's style pick replaces
/// these values.
constexpr Theme default_theme() {
    Theme theme;
    auto &c = theme.colors;
    c.surface = {0.043f, 0.059f, 0.098f};
    c.title_bar = {0.078f, 0.110f, 0.176f};
    c.border = {0.196f, 0.275f, 0.400f};
    c.rule = {0.137f, 0.188f, 0.282f};
    c.band = {0.106f, 0.176f, 0.290f};
    c.section = {0.063f, 0.086f, 0.141f};
    c.text = {0.82f, 0.89f, 1};
    c.bright = {1, 1, 1};
    c.dim = {0.50f, 0.58f, 0.72f};
    c.accent = {0.25f, 0.65f, 1};
    c.value = {0.55f, 0.85f, 1};
    c.on = {0.35f, 0.90f, 0.55f};
    c.button = {0.106f, 0.153f, 0.243f};
    c.warning = {1, 0.78f, 0.25f};
    c.danger = {1, 0.38f, 0.33f};
    // Eight hues far apart in tone as well as hue, so a legend stays readable for the common
    // forms of color blindness: the Okabe-Ito set, with its black made grey to show on a dark panel.
    c.categories = {{{0.90f, 0.62f, 0.00f},
                     {0.34f, 0.71f, 0.91f},
                     {0.00f, 0.62f, 0.45f},
                     {0.94f, 0.89f, 0.26f},
                     {0.00f, 0.45f, 0.70f},
                     {0.84f, 0.37f, 0.00f},
                     {0.80f, 0.47f, 0.65f},
                     {0.60f, 0.60f, 0.60f}}};
    theme.text = {{{1, c.text}, {1, c.dim}, {1, c.bright}, {2, c.bright}}};
    theme.icons = {{{0, 8, 12, 14, 12, 8, 0},
                    {0, 0, 31, 14, 4, 0, 0},
                    {0, 31, 17, 17, 17, 31, 0},
                    {0, 31, 31, 31, 31, 31, 0},
                    {0, 14, 17, 17, 17, 14, 0},
                    {0, 14, 31, 31, 31, 14, 0},
                    {0, 17, 10, 4, 10, 17, 0},
                    {14, 17, 1, 2, 4, 0, 4}}};
    return theme;
}

} // namespace kinetra::ui
