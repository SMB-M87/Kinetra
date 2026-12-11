#pragma once

// The text interface of Kinetra: draw_text() and text_width() with the UI font, a signed
// distance field baked from Nunito (font.h), and the built-in 5x7 bitmap font, which stays as
// the fallback when the OpenGL context cannot draw the distance field and as a pixel style.

#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/font.h>

#include <algorithm>
#include <array>
#include <string_view>
#include <vector>

namespace kinetra {

/// One character of the built-in bitmap font: seven rows of five pixels, top row first.
/// Bit 4 of each row is the left column, bit 0 the right column.
using Glyph = std::array<unsigned char, 7>;

/// Returns the bitmap for `c`.
///
/// Covers every printable ASCII character: `A`–`Z`, `0`–`9` and all punctuation, so a hint such as
/// "Press ? and rest the pointer" or a status line with `|` loses no character. Lowercase letters
/// use the uppercase glyph, so lowercase text stays readable without a second alphabet. Every
/// other character, including space, is blank. Pure and usable without a Runtime.
constexpr Glyph glyph(char c) {
    // Five-bit rows keep menu/help text independent of external font assets.
    constexpr std::array<Glyph, 26> letters{
        {{14, 17, 17, 31, 17, 17, 17}, {30, 17, 17, 30, 17, 17, 30}, {14, 17, 16, 16, 16, 17, 14},
         {30, 17, 17, 17, 17, 17, 30}, {31, 16, 16, 30, 16, 16, 31}, {31, 16, 16, 30, 16, 16, 16},
         {14, 17, 16, 23, 17, 17, 15}, {17, 17, 17, 31, 17, 17, 17}, {14, 4, 4, 4, 4, 4, 14},
         {7, 2, 2, 2, 18, 18, 12},     {17, 18, 20, 24, 20, 18, 17}, {16, 16, 16, 16, 16, 16, 31},
         {17, 27, 21, 21, 17, 17, 17}, {17, 25, 21, 19, 17, 17, 17}, {14, 17, 17, 17, 17, 17, 14},
         {30, 17, 17, 30, 16, 16, 16}, {14, 17, 17, 17, 21, 18, 13}, {30, 17, 17, 30, 20, 18, 17},
         {15, 16, 16, 14, 1, 1, 30},   {31, 4, 4, 4, 4, 4, 4},       {17, 17, 17, 17, 17, 17, 14},
         {17, 17, 17, 17, 17, 10, 4},  {17, 17, 17, 21, 21, 21, 10}, {17, 17, 10, 4, 10, 17, 17},
         {17, 17, 10, 4, 4, 4, 4},     {31, 1, 2, 4, 8, 16, 31}}};
    constexpr std::array<Glyph, 10> digits{{{14, 17, 19, 21, 25, 17, 14},
                                            {4, 12, 4, 4, 4, 4, 14},
                                            {14, 17, 1, 2, 4, 8, 31},
                                            {30, 1, 1, 14, 1, 1, 30},
                                            {2, 6, 10, 18, 31, 2, 2},
                                            {31, 16, 16, 30, 1, 1, 30},
                                            {14, 16, 16, 30, 17, 17, 14},
                                            {31, 1, 2, 4, 8, 8, 8},
                                            {14, 17, 17, 14, 17, 17, 14},
                                            {14, 17, 17, 15, 1, 1, 14}}};
    if (c >= 'A' && c <= 'Z')
        return letters[static_cast<std::size_t>(c - 'A')];
    if (c >= 'a' && c <= 'z')
        return letters[static_cast<std::size_t>(c - 'a')];
    if (c >= '0' && c <= '9')
        return digits[static_cast<std::size_t>(c - '0')];
    switch (c) {
    case '/':
        return {1, 1, 2, 4, 8, 16, 16};
    case '+':
        return {0, 4, 4, 31, 4, 4, 0};
    case '[':
        return {14, 8, 8, 8, 8, 8, 14};
    case ']':
        return {14, 2, 2, 2, 2, 2, 14};
    case ':':
        return {0, 4, 4, 0, 4, 4, 0};
    case '-':
        return {0, 0, 0, 31, 0, 0, 0};
    case '_':
        return {0, 0, 0, 0, 0, 0, 31};
    case '.':
        return {0, 0, 0, 0, 0, 0, 4};
    case ',':
        return {0, 0, 0, 0, 0, 4, 8};
    case '*':
        return {0, 4, 21, 14, 21, 4, 0};
    // The punctuation of parser diagnostics, such as "expected '[', '{', or a literal;".
    case '{':
        return {6, 8, 8, 16, 8, 8, 6};
    case '}':
        return {12, 2, 2, 1, 2, 2, 12};
    case '(':
        return {2, 4, 8, 8, 8, 4, 2};
    case ')':
        return {8, 4, 2, 2, 2, 4, 8};
    case '\'':
        return {4, 4, 8, 0, 0, 0, 0};
    case '"':
        return {10, 10, 0, 0, 0, 0, 0};
    case ';':
        return {0, 4, 4, 0, 4, 4, 8};
    // The rest of printable ASCII, so no text drawn in the pixel style drops a character.
    case '?':
        return {14, 17, 1, 2, 4, 0, 4};
    case '!':
        return {4, 4, 4, 4, 4, 0, 4};
    case '|':
        return {4, 4, 4, 4, 4, 4, 4};
    case '#':
        return {10, 10, 31, 10, 31, 10, 10};
    case '$':
        return {4, 15, 20, 14, 5, 30, 4};
    case '%':
        return {24, 25, 2, 4, 8, 19, 3};
    case '&':
        return {12, 18, 20, 8, 21, 18, 13};
    case '<':
        return {2, 4, 8, 16, 8, 4, 2};
    case '>':
        return {8, 4, 2, 1, 2, 4, 8};
    case '=':
        return {0, 0, 31, 0, 31, 0, 0};
    case '@':
        return {14, 17, 1, 13, 21, 21, 14};
    case '\\':
        return {16, 16, 8, 4, 2, 1, 1};
    case '^':
        return {4, 10, 17, 0, 0, 0, 0};
    case '`':
        return {8, 8, 4, 0, 0, 0, 0};
    case '~':
        return {0, 0, 8, 21, 2, 0, 0};
    default:
        return {};
    }
}

/// Width of `text` in bitmap-font pixels at scale 1: six per character, less the gap after the
/// last.
constexpr float bitmap_text_width(std::string_view text) {
    return text.empty() ? 0 : static_cast<float>(text.size()) * 6 - 1;
}

/// Draws the bitmap `rows` in logical screen pixels, independent of the world camera.
///
/// `origin` is the top-left corner of the glyph cell; every font pixel is a square of `scale`
/// screen pixels.
inline void draw_glyph(Runtime &runtime, const Glyph &rows, Vec2 origin, float scale, Color color) {
    for (int y = 0; y < 7; ++y)
        for (int x = 0; x < 5; ++x)
            if (rows[static_cast<std::size_t>(y)] & (1 << (4 - x))) {
                const Vec2 center = origin + Vec2{(static_cast<float>(x) + 0.5f) * scale,
                                                  (static_cast<float>(y) + 0.5f) * scale};
                runtime.renderer().box(runtime.camera.screen_to_world(center),
                                       Vec2{scale / 2, scale / 2} / runtime.camera.pixels_per_unit, 0, color);
            }
}

/// Draws `text` with the built-in 5x7 bitmap font in logical screen pixels, independent of the
/// world camera: the pixel style, and draw_text()'s fallback.
///
/// `origin` is the top-left corner of the first character in screen pixels; each character
/// cell is 6 × 7 font pixels of `scale` screen pixels. Characters are mapped by glyph(), byte
/// by byte, so a multi-byte UTF-8 character draws as blanks.
inline void draw_bitmap_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color) {
    for (std::size_t column = 0; column < text.size(); ++column)
        draw_glyph(runtime, glyph(text[column]), origin + Vec2{static_cast<float>(column * 6) * scale, 0},
                   scale, color);
}

/// Extras of draw_text() that keep text readable over a busy scene. Transparent colors, the
/// default, draw none.
struct TextEffects {
    /// A line around every glyph, `outline_width` font pixels wide outside its edge.
    Color outline{0, 0, 0, 0};
    float outline_width{0.5f};
    /// A copy of the text drawn first, `shadow_offset` font pixels down and to the right.
    Color shadow{0, 0, 0, 0};
    Vec2 shadow_offset{0.5f, 0.5f};
};

namespace detail {
/// The glyph quads of the UTF-8 `text` with its top left at `origin` in screen pixels and
/// `scale` screen pixels per font pixel, in world coordinates through `camera`.
inline std::vector<GlyphQuad> glyph_quads(const Camera2D &camera, std::string_view text, Vec2 origin,
                                          float scale) {
    std::vector<GlyphQuad> quads;
    quads.reserve(text.size());
    const float atlas = font::pixels_per_atlas_pixel * scale, unit = font::pixels_per_unit * scale;
    const float baseline = origin.y + font::cap_height * scale;
    float pen = origin.x;
    char32_t previous = 0;
    for (std::size_t at = 0; at < text.size();) {
        const FontGlyph &character = font::glyph(font::next_code_point(text, at));
        if (previous)
            pen += static_cast<float>(font::kerning(previous, character.code)) * unit;
        if (character.width) {
            const Vec2 top_left{pen + character.left * atlas, baseline + character.top * atlas};
            const Vec2 size =
                Vec2{static_cast<float>(character.width), static_cast<float>(character.height)} * atlas;
            const Vec2 texel{static_cast<float>(character.x), static_cast<float>(character.y)};
            quads.push_back(
                {camera.screen_to_world(top_left), camera.screen_to_world(top_left + size), texel,
                 texel + Vec2{static_cast<float>(character.width), static_cast<float>(character.height)}});
        }
        pen += static_cast<float>(character.advance) * unit;
        previous = character.code;
    }
    return quads;
}
} // namespace detail

/// Draws the UTF-8 `text` with the UI font in logical screen pixels, independent of the world
/// camera, sharp at any `scale`, with optional `effects`.
///
/// `origin` is the top-left corner of the first character: capitals stand font::cap_height
/// font pixels tall below it, on a baseline at `origin.y + font::cap_height * scale`, and
/// descenders and accents reach past that box. `scale` is screen pixels per font pixel, as for
/// the bitmap font, and text_width() gives the advance. When the context cannot draw the
/// distance field (Renderer::text_available()), the text falls back to draw_bitmap_text();
/// callers that align text to a right edge or a center measure it with drawn_text_width(),
/// which follows the fallback. Wrapping and fitting still measure with text_width(), so
/// fallback text can run wider than its box there, and stays readable, which is all a fallback
/// has to be.
inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,
                      const TextEffects &effects = {}) {
    auto &renderer = runtime.renderer();
    if (!renderer.text_available()) {
        draw_bitmap_text(runtime, text, origin, scale, color);
        return;
    }
    // An outline in font pixels, in atlas pixels as the renderer takes it, within its spread.
    const float outline = effects.outline.a > 0
                              ? std::min(effects.outline_width / font::pixels_per_atlas_pixel,
                                         static_cast<float>(detail::font_spread))
                              : 0.f;
    if (effects.shadow.a > 0)
        renderer.glyphs(
            detail::glyph_quads(runtime.camera, text, origin + effects.shadow_offset * scale, scale),
            effects.shadow, {effects.shadow, outline});
    renderer.glyphs(detail::glyph_quads(runtime.camera, text, origin, scale), color,
                    {effects.outline, outline});
}

/// Width of `text` in font pixels at scale 1 as draw_text() draws it on `runtime`:
/// text_width() with the UI font, or bitmap_text_width() when the context falls back to the
/// bitmap font (Renderer::text_available()). Measure with it where text is aligned to a right
/// edge or centered, so the fallback text ends where the layout expects.
inline float drawn_text_width(Runtime &runtime, std::string_view text) {
    return runtime.renderer().text_available() ? text_width(text) : bitmap_text_width(text);
}

} // namespace kinetra
