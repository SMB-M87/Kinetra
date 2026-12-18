# Comments of include/kinetra/runtime/ui/cards.h

Raw material, not published: the comments removed from `include/kinetra/runtime/ui/cards.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The picture card and its overlay of the UI kit (SMB-M87/Kinetra-Lab#937): the large cards
````

Before: `#include <kinetra/runtime/renderer.h>`

## Line 3

````cpp
// of the launcher's shelf, and the panel that grows over one of them under the pointer or the
````

Before: `#include <kinetra/runtime/renderer.h>`

## Line 4

````cpp
// focus. A picture card shows a 16:9 picture, a name and up to two lines of summary; its
````

Before: `#include <kinetra/runtime/renderer.h>`

## Line 5

````cpp
// overlay shows the same larger, opaque over whatever lies under it, with a slot for the
````

Before: `#include <kinetra/runtime/renderer.h>`

## Line 6

````cpp
// picture (where the launcher plays the scenario), the name as a title, the wrapped text and
````

Before: `#include <kinetra/runtime/renderer.h>`

## Line 7

````cpp
// a START button.
````

Before: `#include <kinetra/runtime/renderer.h>`

## Line 8

````cpp
//
````

Before: `#include <kinetra/runtime/renderer.h>`

## Line 9

````cpp
// The layout functions are pure, so a menu, its tests and a capture tool cut the same
````

Before: `#include <kinetra/runtime/renderer.h>`

## Line 10

````cpp
// rectangles the widgets draw and pick in. Like the widgets of widgets.h, these draw in the
````

Before: `#include <kinetra/runtime/renderer.h>`

## Line 11

````cpp
// frame's theme and register their rectangle with their card id.
````

Before: `#include <kinetra/runtime/renderer.h>`

## Line 25

````cpp
/// The parts of a picture card over a rectangle, in screen pixels.
````

Before: `struct PictureCardLayout {`

## Line 27

````cpp
/// The 16:9 picture at the top, inside the padding.
````

Before: `Rect picture{};`

## Line 29

````cpp
/// One row under the picture for the name.
````

Before: `Rect name{};`

## Line 31

````cpp
/// Two lines of the small role under the name for the summary.
````

Before: `Rect summary{};`

## Line 35

````cpp
/// The height in screen pixels of a picture card `width` screen pixels wide: the padding, the
````

Before: `float picture_card_height(const Frame &frame, float width);`

## Line 36

````cpp
/// 16:9 picture, the name row and two summary lines.
````

Before: `float picture_card_height(const Frame &frame, float width);`

## Line 39

````cpp
/// The parts of a picture card over `rect`, as picture_card() draws them. A `rect` lower than
````

Before: `PictureCardLayout picture_card_layout(const Frame &frame, Rect rect);`

## Line 40

````cpp
/// picture_card_height() keeps the parts' sizes; what falls below it is not drawn.
````

Before: `PictureCardLayout picture_card_layout(const Frame &frame, Rect rect);`

## Line 43

````cpp
/// `text` wrapped as wrap_text() does to `width` panel pixels in `role` at scale 1, at most
````

Before: `std::vector<std::string> clipped_lines(const Theme &theme, TextRole role, std::string_view text, float width,`

## Line 44

````cpp
/// `max_lines` lines: when more would follow, the last line kept ends in `...`, shortened by
````

Before: `std::vector<std::string> clipped_lines(const Theme &theme, TextRole role, std::string_view text, float width,`

## Line 45

````cpp
/// whole code points until it fits. No lines for zero `max_lines`.
````

Before: `std::vector<std::string> clipped_lines(const Theme &theme, TextRole role, std::string_view text, float width,`

## Line 49

````cpp
/// What a picture card did this frame.
````

Before: `struct PictureCardEvent {`

## Line 51

````cpp
/// Whether the card shows its lit look: the pointer is over it, or the caller passed `lit`.
````

Before: `bool lit{false};`

## Line 53

````cpp
/// Whether the left button went down on it this frame, once per press, as button() does.
````

Before: `bool pressed{false};`

## Line 57

````cpp
/// A picture card over `rect`: `picture` fitted into the 16:9 slot at the top (an empty slot
````

Before: `PictureCardEvent picture_card(Frame &frame, Rect rect, const std::shared_ptr<const RgbaImage> &picture,`

## Line 58

````cpp
/// for a null picture), `name` under it in the heading role (in `accent` unless `accent` is
````

Before: `PictureCardEvent picture_card(Frame &frame, Rect rect, const std::shared_ptr<const RgbaImage> &picture,`

## Line 59

````cpp
/// transparent), and under the name up to two lines of `summary` in the small role's dim color,
````

Before: `PictureCardEvent picture_card(Frame &frame, Rect rect, const std::shared_ptr<const RgbaImage> &picture,`

## Line 60

````cpp
/// cut by clipped_lines(). `lit` gives the lit look, the look under the pointer, for the card
````

Before: `PictureCardEvent picture_card(Frame &frame, Rect rect, const std::shared_ptr<const RgbaImage> &picture,`

## Line 61

````cpp
/// that has the focus. Size it with picture_card_height().
````

Before: `PictureCardEvent picture_card(Frame &frame, Rect rect, const std::shared_ptr<const RgbaImage> &picture,`

## Line 66

````cpp
/// The parts of a card overlay, in screen pixels.
````

Before: `struct CardOverlayLayout {`

## Line 68

````cpp
/// The whole overlay, inside the window.
````

Before: `Rect panel{};`

## Line 70

````cpp
/// The 16:9 slot for the picture, or for a scenario the caller draws there.
````

Before: `Rect picture{};`

## Line 72

````cpp
/// One row for the name, the overlay's title.
````

Before: `Rect title{};`

## Line 74

````cpp
/// The wrapped text, as many lines of the body role as its text needs.
````

Before: `Rect text{};`

## Line 76

````cpp
/// The START button at the bottom left.
````

Before: `Rect start{};`

## Line 78

````cpp
/// Beside the START button, for the hint in the small role.
````

Before: `Rect hint{};`

## Line 82

````cpp
/// How much wider than its card a card overlay grows.
````

Before: `inline constexpr float card_overlay_growth = 1.5f;`

## Line 85

````cpp
/// The parts of the overlay of the card over `anchor`, showing `text`, in a window of
````

Before: `CardOverlayLayout card_overlay_layout(const Frame &frame, Rect anchor, Vec2 viewport, std::string_view text);`

## Line 86

````cpp
/// `viewport` screen pixels: card_overlay_growth times the card's width, centered on the card
````

Before: `CardOverlayLayout card_overlay_layout(const Frame &frame, Rect anchor, Vec2 viewport, std::string_view text);`

## Line 87

````cpp
/// and as high as its content needs, then moved to keep a gap from every window edge, and
````

Before: `CardOverlayLayout card_overlay_layout(const Frame &frame, Rect anchor, Vec2 viewport, std::string_view text);`

## Line 88

````cpp
/// narrowed or lowered where the window is smaller than that.
````

Before: `CardOverlayLayout card_overlay_layout(const Frame &frame, Rect anchor, Vec2 viewport, std::string_view text);`

## Line 91

````cpp
/// A card overlay at card_overlay_layout(): an opaque panel, also where the theme's panel fill
````

Before: `bool card_overlay(Frame &frame, Rect anchor, Vec2 viewport, const std::shared_ptr<const RgbaImage> &picture,`

## Line 92

````cpp
/// lets the world through, so the cards under it do not show; `picture` fitted into its slot
````

Before: `bool card_overlay(Frame &frame, Rect anchor, Vec2 viewport, const std::shared_ptr<const RgbaImage> &picture,`

## Line 93

````cpp
/// (a null picture leaves the slot dark, for the caller to draw a scenario in); `name` as the
````

Before: `bool card_overlay(Frame &frame, Rect anchor, Vec2 viewport, const std::shared_ptr<const RgbaImage> &picture,`

## Line 94

````cpp
/// title (in `accent` unless transparent); `text` wrapped in the body role; a START button and
````

Before: `bool card_overlay(Frame &frame, Rect anchor, Vec2 viewport, const std::shared_ptr<const RgbaImage> &picture,`

## Line 95

````cpp
/// `hint` beside it in the small role's dim color. Returns true on the frame START is pressed.
````

Before: `bool card_overlay(Frame &frame, Rect anchor, Vec2 viewport, const std::shared_ptr<const RgbaImage> &picture,`

## Line 96

````cpp
/// Draw it after the cards and cover() its panel for them on the next frame, so a press on it
````

Before: `bool card_overlay(Frame &frame, Rect anchor, Vec2 viewport, const std::shared_ptr<const RgbaImage> &picture,`

## Line 97

````cpp
/// does not reach a card under it.
````

Before: `bool card_overlay(Frame &frame, Rect anchor, Vec2 viewport, const std::shared_ptr<const RgbaImage> &picture,`

## Line 102

````cpp
// namespace kinetra::ui
````
