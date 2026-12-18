# Comments of include/kinetra/runtime/ui/widgets.h

Raw material, not published: the comments removed from `include/kinetra/runtime/ui/widgets.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The widgets of the UI kit (SMB-M87/Kinetra-Lab#701): panel, button, slider, list, text
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 3

````cpp
// field, card, legend, named bar and object tag. Each
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 4

````cpp
// is one call per frame on a ui::Frame (runtime/ui/frame.h) that draws it in the frame's
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 5

````cpp
// theme, answers the frame's input and registers its rectangle with its card id. Rectangles
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 6

````cpp
// are logical screen pixels, cut with the layout functions of view/ui/layout.h; a widget reads
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 7

````cpp
// only roles and metrics from the theme, so a new look changes no widget.
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 8

````cpp
//
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 9

````cpp
// `card` is the id of the explain card for the widget, such as `demo.panel.layers`; pass an
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 10

````cpp
// empty one only where no card exists yet, which the explain check will report.
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 23

````cpp
/// Draws a panel over `rect`: the theme's panel frame and, unless `title` is empty, a title
````

Before: `Rect panel(Frame &frame, Rect rect, std::string_view title, std::string_view card);`

## Line 24

````cpp
/// bar of one row with `title` in the heading role. Returns the rectangle left for its
````

Before: `Rect panel(Frame &frame, Rect rect, std::string_view title, std::string_view card);`

## Line 25

````cpp
/// content: inside the padding and below the title bar.
````

Before: `Rect panel(Frame &frame, Rect rect, std::string_view title, std::string_view card);`

## Line 28

````cpp
/// A button over `rect` with `label` centered on it, lit while the pointer is over it. Returns
````

Before: `bool button(Frame &frame, Rect rect, std::string_view label, std::string_view card);`

## Line 29

````cpp
/// true on the frame the left button goes down on it, once per press, and never for a press
````

Before: `bool button(Frame &frame, Rect rect, std::string_view label, std::string_view card);`

## Line 30

````cpp
/// elsewhere, also not one dragged onto it.
````

Before: `bool button(Frame &frame, Rect rect, std::string_view label, std::string_view card);`

## Line 33

````cpp
/// The values a slider can take: `min` to `max`, in multiples of `step` from `min` (no steps
````

Before: `struct SliderRange {`

## Line 34

````cpp
/// when `step` is zero or less). `max` below `min` counts as `min`. When `max - min` is not a
````

Before: `struct SliderRange {`

## Line 35

````cpp
/// whole number of steps, `max` itself is a value too, the one value off the steps.
````

Before: `struct SliderRange {`

## Line 42

````cpp
/// A slider over `rect`: a bar filled up to `value` with `label` at its left and the value at
````

Before: `bool slider(Frame &frame, Rect rect, std::string_view label, float &value, SliderRange range,`

## Line 43

````cpp
/// its right. Pressing on it sets `value` from the pointer's position across the bar, and
````

Before: `bool slider(Frame &frame, Rect rect, std::string_view label, float &value, SliderRange range,`

## Line 44

````cpp
/// dragging keeps setting it while the button stays down, also with the pointer beyond the
````

Before: `bool slider(Frame &frame, Rect rect, std::string_view label, float &value, SliderRange range,`

## Line 45

````cpp
/// bar; the wheel over it moves it one step per notch (a twentieth of the range without
````

Before: `bool slider(Frame &frame, Rect rect, std::string_view label, float &value, SliderRange range,`

## Line 46

````cpp
/// steps). The value always ends clamped to `range` and on a step. Returns true when `value`
````

Before: `bool slider(Frame &frame, Rect rect, std::string_view label, float &value, SliderRange range,`

## Line 47

````cpp
/// changed this frame.
````

Before: `bool slider(Frame &frame, Rect rect, std::string_view label, float &value, SliderRange range,`

## Line 51

````cpp
/// `value` clamped to `range` and moved to its nearest step: where a slider leaves it.
````

Before: `float slider_value(float value, SliderRange range);`

## Line 54

````cpp
/// Draws a slider over `rect` as slider() does, without taking input: the bar in the control
````

Before: `void draw_slider(Runtime &runtime, const Theme &theme, Rect rect, std::string_view label, float value,`

## Line 55

````cpp
/// frame (lit when `lit`), filled up to `value`, `label` at its left and slider_text() at its
````

Before: `void draw_slider(Runtime &runtime, const Theme &theme, Rect rect, std::string_view label, float value,`

## Line 56

````cpp
/// right, `theme.metrics.padding` times `scale` from the edges. For a host with its own input,
````

Before: `void draw_slider(Runtime &runtime, const Theme &theme, Rect rect, std::string_view label, float value,`

## Line 57

````cpp
/// such as the settings panel's SliderRow.
````

Before: `void draw_slider(Runtime &runtime, const Theme &theme, Rect rect, std::string_view label, float value,`

## Line 61

````cpp
/// `value` as a slider over `range` shows it: as many decimals as its step needs to be whole
````

Before: `std::string slider_text(float value, SliderRange range);`

## Line 62

````cpp
/// (0.25 two, 2.5 one, 5 none; at most six), two without steps.
````

Before: `std::string slider_text(float value, SliderRange range);`

## Line 65

````cpp
/// What a list keeps from frame to frame; the caller owns it. A new one selects the first
````

Before: `struct ListState {`

## Line 66

````cpp
/// item, shows the list from its top and does not take keys.
````

Before: `struct ListState {`

## Line 68

````cpp
/// The selected item.
````

Before: `std::size_t selected{0};`

## Line 70

````cpp
/// The first item shown, as a row offset; the list keeps it whole and within its items.
````

Before: `float scroll{0};`

## Line 72

````cpp
/// Whether Up and Down move the selection: set by a press on the list, cleared by a press
````

Before: `bool focused{false};`

## Line 73

````cpp
/// elsewhere. The caller may set it, for a list that has the keys from the start.
````

Before: `bool focused{false};`

## Line 75

````cpp
/// A finger's drag over the list that has not yet made a whole row, in rows.
````

Before: `float dragged{0};`

## Line 79

````cpp
/// A list of `items` over `rect`, one row of the theme's row height each, as many as fit.
````

Before: `bool list(Frame &frame, Rect rect, std::span<const std::string> items, ListState &state,`

## Line 80

````cpp
/// A press on a row selects it; Up and Down move the selection while the list is focused, and
````

Before: `bool list(Frame &frame, Rect rect, std::span<const std::string> items, ListState &state,`

## Line 81

````cpp
/// scroll so the selected row stays in view; the wheel over the list scrolls it, one row per
````

Before: `bool list(Frame &frame, Rect rect, std::span<const std::string> items, ListState &state,`

## Line 82

````cpp
/// notch, and a finger dragging over it scrolls it by whole rows, never past its first or last
````

Before: `bool list(Frame &frame, Rect rect, std::span<const std::string> items, ListState &state,`

## Line 83

````cpp
/// item. A tap selects as a press does. A selection past the last item is moved to it.
````

Before: `bool list(Frame &frame, Rect rect, std::span<const std::string> items, ListState &state,`

## Line 84

````cpp
/// Returns true when the selection changed this frame.
````

Before: `bool list(Frame &frame, Rect rect, std::span<const std::string> items, ListState &state,`

## Line 88

````cpp
/// How many rows of the theme's row height fit in `rect` at the frame's scale, at least one:
````

Before: `std::size_t visible_rows(const Frame &frame, Rect rect);`

## Line 89

````cpp
/// the rows list() shows.
````

Before: `std::size_t visible_rows(const Frame &frame, Rect rect);`

## Line 92

````cpp
/// The rectangle of row `row` of a list over `rect` scrolled to `state`, where list() draws
````

Before: `Rect list_row(const Frame &frame, Rect rect, const ListState &state, std::size_t row);`

## Line 93

````cpp
/// and picks it; empty (zero height) for a row out of view. Tests and capture tools click a
````

Before: `Rect list_row(const Frame &frame, Rect rect, const ListState &state, std::size_t row);`

## Line 94

````cpp
/// row here.
````

Before: `Rect list_row(const Frame &frame, Rect rect, const ListState &state, std::size_t row);`

## Line 97

````cpp
/// What a text field keeps from frame to frame; the caller owns it. A new one is empty, holds
````

Before: `struct TextFieldState {`

## Line 98

````cpp
/// at most 64 code points and does not take keys.
````

Before: `struct TextFieldState {`

## Line 100

````cpp
/// The text, UTF-8. The field keeps it whole code points and at most `max_length` of them;
````

Before: `std::string text;`

## Line 101

````cpp
/// it never shortens a text the caller set longer.
````

Before: `std::string text;`

## Line 103

````cpp
/// Where typing goes, as a byte offset into `text`; the field keeps it on a code point.
````

Before: `std::size_t caret{0};`

## Line 105

````cpp
/// The most code points typing adds up to.
````

Before: `std::size_t max_length{64};`

## Line 107

````cpp
/// Whether the field takes the keys and typed text: set by a press on it, cleared by a press
````

Before: `bool focused{false};`

## Line 108

````cpp
/// elsewhere, by Enter and by Escape. The caller may set it, for a field that has the keys
````

Before: `bool focused{false};`

## Line 109

````cpp
/// from the start; the caret then stays where it is.
````

Before: `bool focused{false};`

## Line 113

````cpp
/// What a text field did this frame.
````

Before: `enum class TextFieldEvent {`

## Line 115

````cpp
/// Nothing, or only the caret moved.
````

Before: `none,`

## Line 117

````cpp
/// The text changed.
````

Before: `changed,`

## Line 119

````cpp
/// Enter: the user is done. The field lets go of the keys.
````

Before: `submitted,`

## Line 121

````cpp
/// Escape: the user gave up. The field lets go of the keys and keeps its text; the caller
````

Before: `cancelled,`

## Line 122

````cpp
/// puts back what it had, if it wants to.
````

Before: `cancelled,`

## Line 126

````cpp
/// A one-line text field over `rect`, showing `hint` in the dim color while it is empty. A press
````

Before: `TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,`

## Line 127

````cpp
/// on it takes the keys and puts the caret at the nearest character boundary. While it has the
````

Before: `TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,`

## Line 128

````cpp
/// keys, typed text goes in at the caret (control characters and broken UTF-8 are dropped, and
````

Before: `TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,`

## Line 129

````cpp
/// nothing past `max_length` code points), then Backspace removes the code point before the
````

Before: `TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,`

## Line 130

````cpp
/// caret, Left and Right move the caret one code point, and Enter or Escape end the edit. A
````

Before: `TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,`

## Line 131

````cpp
/// text wider than the field is shown from where the caret stays in view.
````

Before: `TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,`

## Line 132

````cpp
///
````

Before: `TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,`

## Line 133

````cpp
/// The field consumes nothing: the keys and text it acts on stay in the frame's Input for
````

Before: `TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,`

## Line 134

````cpp
/// whatever reads that Input after it. While `state.focused` is true, the caller hands other
````

Before: `TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,`

## Line 135

````cpp
/// readers (its own key bindings, a focused list, the run loop's Escape) an input without them,
````

Before: `TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,`

## Line 136

````cpp
/// such as without_keys() of view/input.h.
````

Before: `TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,`

## Line 140

````cpp
/// `text` cut into lines that fit `width` panel pixels in `role` at scale 1: at spaces where it
````

Before: `std::vector<std::string> wrap_text(const Theme &theme, TextRole role, std::string_view text, float width);`

## Line 141

````cpp
/// can, inside a word only for a word wider than a line, never inside a code point. A newline
````

Before: `std::vector<std::string> wrap_text(const Theme &theme, TextRole role, std::string_view text, float width);`

## Line 142

````cpp
/// starts a new line, so an empty line stays as a blank line; a line's leading spaces indent it
````

Before: `std::vector<std::string> wrap_text(const Theme &theme, TextRole role, std::string_view text, float width);`

## Line 143

````cpp
/// and every line it wraps into (dropped only where they leave no room for a letter). An empty
````

Before: `std::vector<std::string> wrap_text(const Theme &theme, TextRole role, std::string_view text, float width);`

## Line 144

````cpp
/// text gives no lines.
````

Before: `std::vector<std::string> wrap_text(const Theme &theme, TextRole role, std::string_view text, float width);`

## Line 147

````cpp
/// The height in screen pixels card() needs to show `title` and `body` at `width` screen pixels.
````

Before: `float card_height(const Frame &frame, float width, std::string_view title, std::string_view body);`

## Line 150

````cpp
/// An explain card over `rect`: a panel with `title` in the heading role and `body` wrapped by
````

Before: `void card(Frame &frame, Rect rect, std::string_view title, std::string_view body, std::string_view card);`

## Line 151

````cpp
/// the width below it in the body role, newlines kept. Lines that do not fit `rect` are left
````

Before: `void card(Frame &frame, Rect rect, std::string_view title, std::string_view body, std::string_view card);`

## Line 152

````cpp
/// out; size it with card_height().
````

Before: `void card(Frame &frame, Rect rect, std::string_view title, std::string_view body, std::string_view card);`

## Line 155

````cpp
/// One row of a legend: a thing on screen told apart by its color.
````

Before: `struct LegendRow {`

## Line 157

````cpp
/// The color the thing is drawn in; take it from the theme's `categories`.
````

Before: `Color swatch{};`

## Line 160

````cpp
/// The card explaining the thing, registered with the row's rectangle.
````

Before: `std::string card;`

## Line 162

````cpp
/// Whether the thing is shown; a press on the row turns it over.
````

Before: `bool on{true};`

## Line 164

````cpp
/// Why the thing draws nothing right now, such as `no agent has a route`; empty while it
````

Before: `std::string nothing;`

## Line 165

````cpp
/// draws something. The row then says so beside its label.
````

Before: `std::string nothing;`

## Line 169

````cpp
/// What a legend keeps from frame to frame; the caller owns it. A new one is open.
````

Before: `struct LegendState {`

## Line 174

````cpp
/// The note a legend row shows beside its label: `nothing to draw: <reason>`, or empty.
````

Before: `std::string legend_note(const LegendRow &row);`

## Line 177

````cpp
/// The height in screen pixels of a legend with `count` rows: a title row, and one row per item
````

Before: `float legend_height(const Frame &frame, std::size_t count, const LegendState &state);`

## Line 178

````cpp
/// while open.
````

Before: `float legend_height(const Frame &frame, std::size_t count, const LegendState &state);`

## Line 181

````cpp
/// The rectangle of row `row` of a legend over `rect`, where legend() draws and picks it; empty
````

Before: `Rect legend_row(const Frame &frame, Rect rect, const LegendState &state, std::size_t row);`

## Line 182

````cpp
/// (zero height) while the legend is folded or when the row falls outside `rect`.
````

Before: `Rect legend_row(const Frame &frame, Rect rect, const LegendState &state, std::size_t row);`

## Line 185

````cpp
/// A foldable legend over `rect`: a title row with a fold arrow, and while open one row per item
````

Before: `bool legend(Frame &frame, Rect rect, std::string_view title, std::span<LegendRow> rows, LegendState &state,`

## Line 186

````cpp
/// with its swatch, label, note and a check showing `on`. A press on the title row folds or opens
````

Before: `bool legend(Frame &frame, Rect rect, std::string_view title, std::span<LegendRow> rows, LegendState &state,`

## Line 187

````cpp
/// it; a press on a row turns its `on` over. Every shown row registers its own card after the
````

Before: `bool legend(Frame &frame, Rect rect, std::string_view title, std::span<LegendRow> rows, LegendState &state,`

## Line 188

````cpp
/// legend's. Returns true when a row's `on` changed this frame.
````

Before: `bool legend(Frame &frame, Rect rect, std::string_view title, std::span<LegendRow> rows, LegendState &state,`

## Line 192

````cpp
/// `label`, `value` and `unit` as a named bar shows them, such as `ALIVE 42 agents`: the value
````

Before: `std::string named_bar_text(std::string_view label, float value, std::string_view unit);`

## Line 193

````cpp
/// whole when it is, with one decimal otherwise; no unit when `unit` is empty.
````

Before: `std::string named_bar_text(std::string_view label, float value, std::string_view unit);`

## Line 196

````cpp
/// A named bar over `rect`: filled in `color` up to `value` out of `maximum` (empty at zero or
````

Before: `void named_bar(Frame &frame, Rect rect, std::string_view label, float value, float maximum,`

## Line 197

````cpp
/// less, full at `maximum` or more, empty for a `maximum` of zero or less) with named_bar_text()
````

Before: `void named_bar(Frame &frame, Rect rect, std::string_view label, float value, float maximum,`

## Line 198

````cpp
/// inside it. Shows a value; takes no input.
````

Before: `void named_bar(Frame &frame, Rect rect, std::string_view label, float value, float maximum,`

## Line 202

````cpp
/// Where tag() draws `text` for an object at world `point` of world radius `radius`: centered
````

Before: `Rect tag_rect(const Frame &frame, const Camera2D &camera, Vec2 point, float radius, std::string_view text);`

## Line 203

````cpp
/// above the object's top on screen, a gap clear of it. Its size is screen pixels in the
````

Before: `Rect tag_rect(const Frame &frame, const Camera2D &camera, Vec2 point, float radius, std::string_view text);`

## Line 204

````cpp
/// small text role at the frame's scale, the same at every camera zoom, so the word stays
````

Before: `Rect tag_rect(const Frame &frame, const Camera2D &camera, Vec2 point, float radius, std::string_view text);`

## Line 205

````cpp
/// readable however far the camera is out.
````

Before: `Rect tag_rect(const Frame &frame, const Camera2D &camera, Vec2 point, float radius, std::string_view text);`

## Line 208

````cpp
/// An object tag: `text` in `color` on a dark backing at tag_rect(), registered with `card`.
````

Before: `Rect tag(Frame &frame, const Camera2D &camera, Vec2 point, float radius, std::string_view text, Color color,`

## Line 209

````cpp
/// Returns its rectangle.
````

Before: `Rect tag(Frame &frame, const Camera2D &camera, Vec2 point, float radius, std::string_view text, Color color,`

## Line 213

````cpp
// namespace kinetra::ui
````
