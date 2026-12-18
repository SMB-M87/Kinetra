# Comments of include/kinetra/runtime/bitmap_text.h

Raw material, not published: the comments removed from `include/kinetra/runtime/bitmap_text.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 3

````cpp
// The text interface of Kinetra: draw_text() and text_width() with the UI font, a signed
````

Before: `#include <kinetra/runtime/engine.h>`

## Line 4

````cpp
// distance field baked from Nunito (font.h), and the built-in 5x7 bitmap font, which stays as
````

Before: `#include <kinetra/runtime/engine.h>`

## Line 5

````cpp
// the fallback when the OpenGL context cannot draw the distance field and as a pixel style.
````

Before: `#include <kinetra/runtime/engine.h>`

## Line 17

````cpp
/// One character of the built-in bitmap font: seven rows of five pixels, top row first.
````

Before: `using Glyph = std::array<unsigned char, 7>;`

## Line 18

````cpp
/// Bit 4 of each row is the left column, bit 0 the right column.
````

Before: `using Glyph = std::array<unsigned char, 7>;`

## Line 21

````cpp
/// Returns the bitmap for `c`.
````

Before: `constexpr Glyph glyph(char c) {`

## Line 22

````cpp
///
````

Before: `constexpr Glyph glyph(char c) {`

## Line 23

````cpp
/// Covers every printable ASCII character: `A`–`Z`, `0`–`9` and all punctuation, so a hint such as
````

Before: `constexpr Glyph glyph(char c) {`

## Line 24

````cpp
/// "Press ? and rest the pointer" or a status line with `|` loses no character. Lowercase letters
````

Before: `constexpr Glyph glyph(char c) {`

## Line 25

````cpp
/// use the uppercase glyph, so lowercase text stays readable without a second alphabet. Every
````

Before: `constexpr Glyph glyph(char c) {`

## Line 26

````cpp
/// other character, including space, is blank. Pure and usable without a Runtime.
````

Before: `constexpr Glyph glyph(char c) {`

## Line 28

````cpp
// Five-bit rows keep menu/help text independent of external font assets.
````

Before: `constexpr std::array<Glyph, 26> letters{`

## Line 76

````cpp
// The punctuation of parser diagnostics, such as "expected '[', '{', or a literal;".
````

Before: `case '{':`

## Line 91

````cpp
// The rest of printable ASCII, so no text drawn in the pixel style drops a character.
````

Before: `case '?':`

## Line 127

````cpp
/// Width of `text` in bitmap-font pixels at scale 1: six per character, less the gap after the
````

Before: `constexpr float bitmap_text_width(std::string_view text) {`

## Line 128

````cpp
/// last.
````

Before: `constexpr float bitmap_text_width(std::string_view text) {`

## Line 133

````cpp
/// Draws the bitmap `rows` in logical screen pixels, independent of the world camera.
````

Before: `inline void draw_glyph(Runtime &runtime, const Glyph &rows, Vec2 origin, float scale, Color color) {`

## Line 134

````cpp
///
````

Before: `inline void draw_glyph(Runtime &runtime, const Glyph &rows, Vec2 origin, float scale, Color color) {`

## Line 135

````cpp
/// `origin` is the top-left corner of the glyph cell; every font pixel is a square of `scale`
````

Before: `inline void draw_glyph(Runtime &runtime, const Glyph &rows, Vec2 origin, float scale, Color color) {`

## Line 136

````cpp
/// screen pixels.
````

Before: `inline void draw_glyph(Runtime &runtime, const Glyph &rows, Vec2 origin, float scale, Color color) {`

## Line 148

````cpp
/// Draws `text` with the built-in 5x7 bitmap font in logical screen pixels, independent of the
````

Before: `inline void draw_bitmap_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color) {`

## Line 149

````cpp
/// world camera: the pixel style, and draw_text()'s fallback.
````

Before: `inline void draw_bitmap_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color) {`

## Line 150

````cpp
///
````

Before: `inline void draw_bitmap_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color) {`

## Line 151

````cpp
/// `origin` is the top-left corner of the first character in screen pixels; each character
````

Before: `inline void draw_bitmap_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color) {`

## Line 152

````cpp
/// cell is 6 × 7 font pixels of `scale` screen pixels. Characters are mapped by glyph(), byte
````

Before: `inline void draw_bitmap_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color) {`

## Line 153

````cpp
/// by byte, so a multi-byte UTF-8 character draws as blanks.
````

Before: `inline void draw_bitmap_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color) {`

## Line 160

````cpp
/// Extras of draw_text() that keep text readable over a busy scene. Transparent colors, the
````

Before: `struct TextEffects {`

## Line 161

````cpp
/// default, draw none.
````

Before: `struct TextEffects {`

## Line 163

````cpp
/// A line around every glyph, `outline_width` font pixels wide outside its edge.
````

Before: `Color outline{0, 0, 0, 0};`

## Line 166

````cpp
/// A copy of the text drawn first, `shadow_offset` font pixels down and to the right.
````

Before: `Color shadow{0, 0, 0, 0};`

## Line 172

````cpp
/// The glyph quads of the UTF-8 `text` with its top left at `origin` in screen pixels and
````

Before: `inline std::vector<GlyphQuad> glyph_quads(const Camera2D &camera, std::string_view text, Vec2 origin,`

## Line 173

````cpp
/// `scale` screen pixels per font pixel, in world coordinates through `camera`.
````

Before: `inline std::vector<GlyphQuad> glyph_quads(const Camera2D &camera, std::string_view text, Vec2 origin,`

## Line 200

````cpp
// namespace detail
````

Before: `inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,`

## Line 202

````cpp
/// Draws the UTF-8 `text` with the UI font in logical screen pixels, independent of the world
````

Before: `inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,`

## Line 203

````cpp
/// camera, sharp at any `scale`, with optional `effects`.
````

Before: `inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,`

## Line 204

````cpp
///
````

Before: `inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,`

## Line 205

````cpp
/// `origin` is the top-left corner of the first character: capitals stand font::cap_height
````

Before: `inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,`

## Line 206

````cpp
/// font pixels tall below it, on a baseline at `origin.y + font::cap_height * scale`, and
````

Before: `inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,`

## Line 207

````cpp
/// descenders and accents reach past that box. `scale` is screen pixels per font pixel, as for
````

Before: `inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,`

## Line 208

````cpp
/// the bitmap font, and text_width() gives the advance. When the context cannot draw the
````

Before: `inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,`

## Line 209

````cpp
/// distance field (Renderer::text_available()), the text falls back to draw_bitmap_text();
````

Before: `inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,`

## Line 210

````cpp
/// callers that align text to a right edge or a center measure it with drawn_text_width(),
````

Before: `inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,`

## Line 211

````cpp
/// which follows the fallback. Wrapping and fitting still measure with text_width(), so
````

Before: `inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,`

## Line 212

````cpp
/// fallback text can run wider than its box there, and stays readable, which is all a fallback
````

Before: `inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,`

## Line 213

````cpp
/// has to be.
````

Before: `inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,`

## Line 221

````cpp
// An outline in font pixels, in atlas pixels as the renderer takes it, within its spread.
````

Before: `const float outline = effects.outline.a > 0`

## Line 234

````cpp
/// Width of `text` in font pixels at scale 1 as draw_text() draws it on `runtime`:
````

Before: `inline float drawn_text_width(Runtime &runtime, std::string_view text) {`

## Line 235

````cpp
/// text_width() with the UI font, or bitmap_text_width() when the context falls back to the
````

Before: `inline float drawn_text_width(Runtime &runtime, std::string_view text) {`

## Line 236

````cpp
/// bitmap font (Renderer::text_available()). Measure with it where text is aligned to a right
````

Before: `inline float drawn_text_width(Runtime &runtime, std::string_view text) {`

## Line 237

````cpp
/// edge or centered, so the fallback text ends where the layout expects.
````

Before: `inline float drawn_text_width(Runtime &runtime, std::string_view text) {`

## Line 242

````cpp
// namespace kinetra
````
