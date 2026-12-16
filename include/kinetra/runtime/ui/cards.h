#pragma once
// The picture card and its overlay of the UI kit (SMB-M87/Kinetra-Lab#937): the large cards
// of the launcher's shelf, and the panel that grows over one of them under the pointer or the
// focus. A picture card shows a 16:9 picture, a name and up to two lines of summary; its
// overlay shows the same larger, opaque over whatever lies under it, with a slot for the
// picture (where the launcher plays the scenario), the name as a title, the wrapped text and
// a START button.
//
// The layout functions are pure, so a menu, its tests and a capture tool cut the same
// rectangles the widgets draw and pick in. Like the widgets of widgets.h, these draw in the
// frame's theme and register their rectangle with their card id.

#include <kinetra/runtime/renderer.h>
#include <kinetra/runtime/ui/frame.h>
#include <kinetra/runtime/ui/widgets.h>

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra::ui {

/// The parts of a picture card over a rectangle, in screen pixels.
struct PictureCardLayout {
    /// The 16:9 picture at the top, inside the padding.
    Rect picture{};
    /// One row under the picture for the name.
    Rect name{};
    /// Two lines of the small role under the name for the summary.
    Rect summary{};
};

/// The height in screen pixels of a picture card `width` screen pixels wide: the padding, the
/// 16:9 picture, the name row and two summary lines.
float picture_card_height(const Frame &frame, float width);

/// The parts of a picture card over `rect`, as picture_card() draws them. A `rect` lower than
/// picture_card_height() keeps the parts' sizes; what falls below it is not drawn.
PictureCardLayout picture_card_layout(const Frame &frame, Rect rect);

/// `text` wrapped as wrap_text() does to `width` panel pixels in `role` at scale 1, at most
/// `max_lines` lines: when more would follow, the last line kept ends in `...`, shortened by
/// whole code points until it fits. No lines for zero `max_lines`.
std::vector<std::string> clipped_lines(const Theme &theme, TextRole role, std::string_view text, float width,
                                       std::size_t max_lines);

/// What a picture card did this frame.
struct PictureCardEvent {
    /// Whether the card shows its lit look: the pointer is over it, or the caller passed `lit`.
    bool lit{false};
    /// Whether the left button went down on it this frame, once per press, as button() does.
    bool pressed{false};
};

/// A picture card over `rect`: `picture` fitted into the 16:9 slot at the top (an empty slot
/// for a null picture), `name` under it in the heading role (in `accent` unless `accent` is
/// transparent), and under the name up to two lines of `summary` in the small role's dim color,
/// cut by clipped_lines(). `lit` gives the lit look, the look under the pointer, for the card
/// that has the focus. Size it with picture_card_height().
PictureCardEvent picture_card(Frame &frame, Rect rect, const std::shared_ptr<const RgbaImage> &picture,
                              std::string_view name, std::string_view summary, Color accent, bool lit,
                              std::string_view card);

/// The parts of a card overlay, in screen pixels.
struct CardOverlayLayout {
    /// The whole overlay, inside the window.
    Rect panel{};
    /// The 16:9 slot for the picture, or for a scenario the caller draws there.
    Rect picture{};
    /// One row for the name, the overlay's title.
    Rect title{};
    /// The wrapped text, as many lines of the body role as its text needs.
    Rect text{};
    /// The START button at the bottom left.
    Rect start{};
    /// Beside the START button, for the hint in the small role.
    Rect hint{};
};

/// How much wider than its card a card overlay grows.
inline constexpr float card_overlay_growth = 1.5f;

/// The parts of the overlay of the card over `anchor`, showing `text`, in a window of
/// `viewport` screen pixels: card_overlay_growth times the card's width, centered on the card
/// and as high as its content needs, then moved to keep a gap from every window edge, and
/// narrowed or lowered where the window is smaller than that.
CardOverlayLayout card_overlay_layout(const Frame &frame, Rect anchor, Vec2 viewport, std::string_view text);

/// A card overlay at card_overlay_layout(): an opaque panel, also where the theme's panel fill
/// lets the world through, so the cards under it do not show; `picture` fitted into its slot
/// (a null picture leaves the slot dark, for the caller to draw a scenario in); `name` as the
/// title (in `accent` unless transparent); `text` wrapped in the body role; a START button and
/// `hint` beside it in the small role's dim color. Returns true on the frame START is pressed.
/// Draw it after the cards and cover() its panel for them on the next frame, so a press on it
/// does not reach a card under it.
bool card_overlay(Frame &frame, Rect anchor, Vec2 viewport, const std::shared_ptr<const RgbaImage> &picture,
                  std::string_view name, std::string_view text, Color accent, std::string_view hint,
                  std::string_view card);

} // namespace kinetra::ui
