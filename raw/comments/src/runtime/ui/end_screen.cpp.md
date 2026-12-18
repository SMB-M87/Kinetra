# Comments of src/runtime/ui/end_screen.cpp

Raw material, not published: the comments removed from `src/runtime/ui/end_screen.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// Screen pixels of one line of text in `role`, with the gap below it.
````

Before: `float line_height(const Frame &frame, TextRole role) {`

## Line 20

````cpp
/// Width of `text` in `role` in screen pixels, as it is drawn.
````

Before: `float drawn_width(const Frame &frame, TextRole role, std::string_view text) {`

## Line 27

````cpp
/// The card's padding in screen pixels: twice a panel's, as the card is a screen of its own.
````

Before: `float card_padding(const Frame &frame) {`

## Line 32

````cpp
/// The space between the card's parts in screen pixels.
````

Before: `float part_gap(const Frame &frame) {`

## Line 37

````cpp
/// `width` screen pixels as panel pixels at scale 1, the width wrap_text() takes.
````

Before: `float wrap_width(const Frame &frame, float width) {`

## Line 46

````cpp
/// Height of a graph's plot area: four rows.
````

Before: `float plot_height(const Frame &frame) {`

## Line 51

````cpp
/// Rows and the height of one row of a figure section with `columns` columns.
````

Before: `struct FigureGrid {`

## Line 106

````cpp
/// Text lines from the top of `rect`, as many as fit.
````

Before: `void draw_lines(Frame &frame, Rect rect, TextRole role, const std::vector<std::string> &lines, Color color) {`

## Line 182

````cpp
// namespace
````

Before: `void EndScreenState::advance(double real_seconds) {`

## Line 231

````cpp
// A badge keeps the title's right end: a long title stops short of it.
````

Before: `const float title_width = screen.badge.empty() ? inner_width : std::max(0.f, inner_width - badge.x - gap);`

## Line 239

````cpp
// The action and its hint keep the bottom of the card; the parts above stop where they would
````

Before: `float action_top = layout.card.bottom() - padding - bottom_height;`

## Line 240

````cpp
// run into it. In a card too short for them, the hint and the padding go first, and the
````

Before: `float action_top = layout.card.bottom() - padding - bottom_height;`

## Line 241

````cpp
// action shrinks to the card as the last resort: it is always there to take.
````

Before: `float action_top = layout.card.bottom() - padding - bottom_height;`

## Line 341

````cpp
// A finger that touched during the lock is no fresh press when it lifts after it: its tap is
````

Before: `std::vector<std::int64_t> &locked = state.locked_fingers;`

## Line 342

````cpp
// the pointer's press of this frame, so the press is dropped, the button's too.
````

Before: `std::vector<std::int64_t> &locked = state.locked_fingers;`

## Line 351

````cpp
// A new finger with an id seen before.
````

Before: `else if (known != locked.end() && finger.ended)`

## Line 364

````cpp
// Widgets called after it, under the backdrop, get no press.
````

Before: `return state.unlocked() && (((pressed || clicked) && !locked_tap) || actions[UiAction::confirm].started);`

## Line 368

````cpp
// namespace kinetra::ui
````
