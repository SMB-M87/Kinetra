# Comments of include/kinetra/runtime/hud_text.h

Raw material, not published: the comments removed from `include/kinetra/runtime/hud_text.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The style of the text an application lays over its view: statistics lines at the bottom of
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 3

````cpp
// the window and an error message directly above them. Every application and the launch menu
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 4

````cpp
// draw with these, so an error reads the same everywhere.
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 16

````cpp
/// Screen pixels per font pixel of HUD text.
````

Before: `inline constexpr float text_scale = 1.5f;`

## Line 18

````cpp
/// Height of one HUD line in screen pixels: the 7-pixel glyph at text_scale plus a gap.
````

Before: `inline constexpr float line_height = 20;`

## Line 20

````cpp
/// Distance of HUD text from the left and right edges of the viewport, in screen pixels.
````

Before: `inline constexpr float margin = 10;`

## Line 22

````cpp
/// Text of the statistics lines.
````

Before: `inline constexpr Color statistics_color{1, 1, 0};`

## Line 24

````cpp
/// Text of an error message: a clear red that stands out from the yellow statistics.
````

Before: `inline constexpr Color error_color{1, 0.25f, 0.25f};`

## Line 26

````cpp
/// Marks the end of an error message that was cut to its maximum number of lines.
````

Before: `inline constexpr std::string_view cut_mark = "...";`

## Line 29

````cpp
/// Width in font pixels (at scale 1) that one line of HUD text may take across a viewport
````

Before: `constexpr float line_width(float width) {`

## Line 30

````cpp
/// `width` screen pixels wide, with a margin on each side; never negative.
````

Before: `constexpr float line_width(float width) {`

## Line 36

````cpp
/// Top of HUD line `line` in screen pixels, counted from the bottom of `viewport`: line 1 is
````

Before: `constexpr float line_top(Vec2 viewport, int line) {`

## Line 37

````cpp
/// the lowest.
````

Before: `constexpr float line_top(Vec2 viewport, int line) {`

## Line 42

````cpp
/// Whole HUD lines that fit between screen y `top` and the bottom of `viewport`; zero when
````

Before: `constexpr int lines_below(Vec2 viewport, float top) {`

## Line 43

````cpp
/// `top` is at or below the bottom.
````

Before: `constexpr int lines_below(Vec2 viewport, float top) {`

## Line 49

````cpp
/// The UTF-8 `text` split into lines at most `max_width` font pixels wide at scale 1
````

Before: `inline std::vector<std::string_view> wrap(std::string_view text, float max_width) {`

## Line 50

````cpp
/// (text_width()). A line breaks at the last space that fits and drops the spaces on both
````

Before: `inline std::vector<std::string_view> wrap(std::string_view text, float max_width) {`

## Line 51

````cpp
/// sides of the break; a word wider than a line, or a break before the first word, cuts at the
````

Before: `inline std::vector<std::string_view> wrap(std::string_view text, float max_width) {`

## Line 52

````cpp
/// line's end between two code points, and a line holds at least one character, so wrapping
````

Before: `inline std::vector<std::string_view> wrap(std::string_view text, float max_width) {`

## Line 53

````cpp
/// always moves forward. Empty text gives no lines. The views point into `text`. Throws
````

Before: `inline std::vector<std::string_view> wrap(std::string_view text, float max_width) {`

## Line 54

````cpp
/// std::invalid_argument for a width that is not positive.
````

Before: `inline std::vector<std::string_view> wrap(std::string_view text, float max_width) {`

## Line 71

````cpp
// Prefer the last space within reach, so words stay whole.
````

Before: `line = trimmed(text.substr(0, space));`

## Line 75

````cpp
// No space, or only spaces before it: cut the line at its end, after one character at least.
````

Before: `if (line.empty() && used != text.size()) {`

## Line 85

````cpp
// Every space at a break goes, so the next line starts with its word.
````

Before: `while (!text.empty() && text.front() == ' ')`

## Line 92

````cpp
/// The lines of an error `message` as draw_error() shows them: wrapped to `max_width` font
````

Before: `inline std::vector<std::string> error_lines(std::string_view message, float max_width, int max_lines) {`

## Line 93

````cpp
/// pixels, and at most `max_lines`, where a cut message ends its last line with cut_mark, or as
````

Before: `inline std::vector<std::string> error_lines(std::string_view message, float max_width, int max_lines) {`

## Line 94

````cpp
/// much of it as fits. No line is wider than `max_width`. Zero `max_lines` gives no lines.
````

Before: `inline std::vector<std::string> error_lines(std::string_view message, float max_width, int max_lines) {`

## Line 95

````cpp
/// Throws std::invalid_argument for a width that is not positive.
````

Before: `inline std::vector<std::string> error_lines(std::string_view message, float max_width, int max_lines) {`

## Line 102

````cpp
// A line narrower than the mark keeps as much of the mark as fits, never more.
````

Before: `const auto mark = fitting_prefix(cut_mark, max_width);`

## Line 109

````cpp
/// Draws `text` on HUD line `line` (1 is the lowest) at the left margin, in logical screen
````

Before: `inline void draw_line(Runtime &runtime, std::string_view text, int line, Color color) {`

## Line 110

````cpp
/// pixels, inside a frame the caller began.
````

Before: `inline void draw_line(Runtime &runtime, std::string_view text, int line, Color color) {`

## Line 115

````cpp
/// Draws the error `message` in error_color, wrapped to the viewport width (nothing in a
````

Before: `inline int draw_error(Runtime &runtime, std::string_view message, int line, int max_lines) {`

## Line 116

````cpp
/// viewport too narrow for text), with its last line
````

Before: `inline int draw_error(Runtime &runtime, std::string_view message, int line, int max_lines) {`

## Line 117

````cpp
/// on HUD line `line` and the lines before it above, at most `max_lines` (see error_lines()).
````

Before: `inline int draw_error(Runtime &runtime, std::string_view message, int line, int max_lines) {`

## Line 118

````cpp
/// Returns the number of lines drawn, so the caller can place its next text above them; an
````

Before: `inline int draw_error(Runtime &runtime, std::string_view message, int line, int max_lines) {`

## Line 119

````cpp
/// empty message draws nothing and returns zero.
````

Before: `inline int draw_error(Runtime &runtime, std::string_view message, int line, int max_lines) {`

## Line 130

````cpp
// namespace kinetra::hud
````
