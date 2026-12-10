#pragma once
// The widgets of the UI kit (SMB-M87/Kinetra-Lab#701): panel, button, slider and list. Each
// is one call per frame on a ui::Frame (runtime/ui/frame.h) that draws it in the frame's
// theme, answers the frame's input and registers its rectangle with its card id. Rectangles
// are logical screen pixels, cut with the layout functions of view/ui/layout.h; a widget reads
// only roles and metrics from the theme, so a new look changes no widget.
//
// `card` is the id of the explain card for the widget, such as `demo.panel.layers`; pass an
// empty one only where no card exists yet, which the explain check will report.

#include <kinetra/runtime/ui/frame.h>

#include <cstddef>
#include <span>
#include <string>
#include <string_view>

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
};

/// A list of `items` over `rect`, one row of the theme's row height each, as many as fit.
/// A press on a row selects it; Up and Down move the selection while the list is focused, and
/// scroll so the selected row stays in view; the wheel over the list scrolls it, one row per
/// notch, never past its first or last item. A selection past the last item is moved to it.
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

} // namespace kinetra::ui
