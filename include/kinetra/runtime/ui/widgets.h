#pragma once
// The widgets of the UI kit (SMB-M87/Kinetra-Lab#701): panel, button, slider, list, text
// field, card, legend, named bar and object tag. Each
// is one call per frame on a ui::Frame (runtime/ui/frame.h) that draws it in the frame's
// theme, answers the frame's input and registers its rectangle with its card id. Rectangles
// are logical screen pixels, cut with the layout functions of view/ui/layout.h; a widget reads
// only roles and metrics from the theme, so a new look changes no widget.
//
// `card` is the id of the explain card for the widget, such as `demo.panel.layers`; pass an
// empty one only where no card exists yet, which the explain check will report.

#include <kinetra/runtime/ui/frame.h>
#include <kinetra/view/camera.h>

#include <cstddef>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra::ui {

/// Draws a panel over `rect`: the theme's panel frame and, unless `title` is empty, a title
/// bar of one row with `title` in the heading role. Returns the rectangle left for its
/// content: inside the padding and below the title bar.
Rect panel(Frame &frame, Rect rect, std::string_view title, std::string_view card);

/// A button over `rect` with `label` centered on it, lit while the pointer is over it. Returns
/// true on the frame the left button goes down on it, once per press, and never for a press
/// elsewhere, also not one dragged onto it.
bool button(Frame &frame, Rect rect, std::string_view label, std::string_view card);

/// The values a slider can take: `min` to `max`, in multiples of `step` from `min` (no steps
/// when `step` is zero or less). `max` below `min` counts as `min`. When `max - min` is not a
/// whole number of steps, `max` itself is a value too, the one value off the steps.
struct SliderRange {
    float min{0};
    float max{1};
    float step{0};
};

/// A slider over `rect`: a bar filled up to `value` with `label` at its left and the value at
/// its right. Pressing on it sets `value` from the pointer's position across the bar, and
/// dragging keeps setting it while the button stays down, also with the pointer beyond the
/// bar; the wheel over it moves it one step per notch (a twentieth of the range without
/// steps). The value always ends clamped to `range` and on a step. Returns true when `value`
/// changed this frame.
bool slider(Frame &frame, Rect rect, std::string_view label, float &value, SliderRange range,
            std::string_view card);

/// `value` clamped to `range` and moved to its nearest step: where a slider leaves it.
float slider_value(float value, SliderRange range);

/// Draws a slider over `rect` as slider() does, without taking input: the bar in the control
/// frame (lit when `lit`), filled up to `value`, `label` at its left and slider_text() at its
/// right, `theme.metrics.padding` times `scale` from the edges. For a host with its own input,
/// such as the settings panel's SliderRow.
void draw_slider(Runtime &runtime, const Theme &theme, Rect rect, std::string_view label, float value,
                 SliderRange range, float scale, bool lit);

/// `value` as a slider over `range` shows it: as many decimals as its step needs to be whole
/// (0.25 two, 2.5 one, 5 none; at most six), two without steps.
std::string slider_text(float value, SliderRange range);

/// What a list keeps from frame to frame; the caller owns it. A new one selects the first
/// item, shows the list from its top and does not take keys.
struct ListState {
    /// The selected item.
    std::size_t selected{0};
    /// The first item shown, as a row offset; the list keeps it whole and within its items.
    float scroll{0};
    /// Whether Up and Down move the selection: set by a press on the list, cleared by a press
    /// elsewhere. The caller may set it, for a list that has the keys from the start.
    bool focused{false};
    /// A finger's drag over the list that has not yet made a whole row, in rows.
    float dragged{0};
};

/// A list of `items` over `rect`, one row of the theme's row height each, as many as fit.
/// A press on a row selects it; Up and Down move the selection while the list is focused, and
/// scroll so the selected row stays in view; the wheel over the list scrolls it, one row per
/// notch, and a finger dragging over it scrolls it by whole rows, never past its first or last
/// item. A tap selects as a press does. A selection past the last item is moved to it.
/// Returns true when the selection changed this frame.
bool list(Frame &frame, Rect rect, std::span<const std::string> items, ListState &state,
          std::string_view card);

/// How many rows of the theme's row height fit in `rect` at the frame's scale, at least one:
/// the rows list() shows.
std::size_t visible_rows(const Frame &frame, Rect rect);

/// The rectangle of row `row` of a list over `rect` scrolled to `state`, where list() draws
/// and picks it; empty (zero height) for a row out of view. Tests and capture tools click a
/// row here.
Rect list_row(const Frame &frame, Rect rect, const ListState &state, std::size_t row);

/// What a text field keeps from frame to frame; the caller owns it. A new one is empty, holds
/// at most 64 code points and does not take keys.
struct TextFieldState {
    /// The text, UTF-8. The field keeps it whole code points and at most `max_length` of them;
    /// it never shortens a text the caller set longer.
    std::string text;
    /// Where typing goes, as a byte offset into `text`; the field keeps it on a code point.
    std::size_t caret{0};
    /// The most code points typing adds up to.
    std::size_t max_length{64};
    /// Whether the field takes the keys and typed text: set by a press on it, cleared by a press
    /// elsewhere, by Enter and by Escape. The caller may set it, for a field that has the keys
    /// from the start; the caret then stays where it is.
    bool focused{false};
};

/// What a text field did this frame.
enum class TextFieldEvent {
    /// Nothing, or only the caret moved.
    none,
    /// The text changed.
    changed,
    /// Enter: the user is done. The field lets go of the keys.
    submitted,
    /// Escape: the user gave up. The field lets go of the keys and keeps its text; the caller
    /// puts back what it had, if it wants to.
    cancelled,
};

/// A one-line text field over `rect`, showing `hint` in the dim color while it is empty. A press
/// on it takes the keys and puts the caret at the nearest character boundary. While it has the
/// keys, typed text goes in at the caret (control characters and broken UTF-8 are dropped, and
/// nothing past `max_length` code points), then Backspace removes the code point before the
/// caret, Left and Right move the caret one code point, and Enter or Escape end the edit. A
/// text wider than the field is shown from where the caret stays in view.
///
/// The field consumes nothing: the keys and text it acts on stay in the frame's Input for
/// whatever reads that Input after it. While `state.focused` is true, the caller hands other
/// readers (its own key bindings, a focused list, the run loop's Escape) an input without them,
/// such as without_keys() of view/input.h.
TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,
                          std::string_view card);

/// `text` cut into lines that fit `width` panel pixels in `role` at scale 1: at spaces where it
/// can, inside a word only for a word wider than a line, never inside a code point. A newline
/// starts a new line, so an empty line stays as a blank line; a line's leading spaces indent it
/// and every line it wraps into (dropped only where they leave no room for a letter). An empty
/// text gives no lines.
std::vector<std::string> wrap_text(const Theme &theme, TextRole role, std::string_view text, float width);

/// The height in screen pixels card() needs to show `title` and `body` at `width` screen pixels.
float card_height(const Frame &frame, float width, std::string_view title, std::string_view body);

/// An explain card over `rect`: a panel with `title` in the heading role and `body` wrapped by
/// the width below it in the body role, newlines kept. Lines that do not fit `rect` are left
/// out; size it with card_height().
void card(Frame &frame, Rect rect, std::string_view title, std::string_view body, std::string_view card);

/// One row of a legend: a thing on screen told apart by its color.
struct LegendRow {
    /// The color the thing is drawn in; take it from the theme's `categories`.
    Color swatch{};
    std::string label;
    /// The card explaining the thing, registered with the row's rectangle.
    std::string card;
    /// Whether the thing is shown; a press on the row turns it over.
    bool on{true};
    /// Why the thing draws nothing right now, such as `no agent has a route`; empty while it
    /// draws something. The row then says so beside its label.
    std::string nothing;
};

/// What a legend keeps from frame to frame; the caller owns it. A new one is open.
struct LegendState {
    bool open{true};
};

/// The note a legend row shows beside its label: `nothing to draw: <reason>`, or empty.
std::string legend_note(const LegendRow &row);

/// The height in screen pixels of a legend with `count` rows: a title row, and one row per item
/// while open.
float legend_height(const Frame &frame, std::size_t count, const LegendState &state);

/// The rectangle of row `row` of a legend over `rect`, where legend() draws and picks it; empty
/// (zero height) while the legend is folded or when the row falls outside `rect`.
Rect legend_row(const Frame &frame, Rect rect, const LegendState &state, std::size_t row);

/// A foldable legend over `rect`: a title row with a fold arrow, and while open one row per item
/// with its swatch, label, note and a check showing `on`. A press on the title row folds or opens
/// it; a press on a row turns its `on` over. Every shown row registers its own card after the
/// legend's. Returns true when a row's `on` changed this frame.
bool legend(Frame &frame, Rect rect, std::string_view title, std::span<LegendRow> rows, LegendState &state,
            std::string_view card);

/// `label`, `value` and `unit` as a named bar shows them, such as `ALIVE 42 agents`: the value
/// whole when it is, with one decimal otherwise; no unit when `unit` is empty.
std::string named_bar_text(std::string_view label, float value, std::string_view unit);

/// A named bar over `rect`: filled in `color` up to `value` out of `maximum` (empty at zero or
/// less, full at `maximum` or more, empty for a `maximum` of zero or less) with named_bar_text()
/// inside it. Shows a value; takes no input.
void named_bar(Frame &frame, Rect rect, std::string_view label, float value, float maximum,
               std::string_view unit, Color color, std::string_view card);

/// Where tag() draws `text` for an object at world `point` of world radius `radius`: centered
/// above the object's top on screen, a gap clear of it. Its size is screen pixels in the
/// small text role at the frame's scale, the same at every camera zoom, so the word stays
/// readable however far the camera is out.
Rect tag_rect(const Frame &frame, const Camera2D &camera, Vec2 point, float radius, std::string_view text);

/// An object tag: `text` in `color` on a dark backing at tag_rect(), registered with `card`.
/// Returns its rectangle.
Rect tag(Frame &frame, const Camera2D &camera, Vec2 point, float radius, std::string_view text, Color color,
         std::string_view card);

} // namespace kinetra::ui
