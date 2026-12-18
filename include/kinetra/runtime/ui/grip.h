#pragma once
// Grips and title-row buttons of the UI kit (SMB-M87/Kinetra-Lab#943): a player moves a HUD
// element in play by the small grip beside it, without an edit mode, and minimizes or fades
// a panel by small square buttons in its title row. Window geometry and input only: the
// element's rectangle, the area, the snap and the cards are the caller's, and the caller
// turns a released drag into a placement (view/ui/placement.h) and keeps it.

#include <kinetra/runtime/ui/frame.h>

#include <cstdint>
#include <optional>
#include <string_view>

namespace kinetra::ui {

/// What a grip keeps from frame to frame; the caller owns one per grip. A new one holds no
/// drag.
struct GripState {
    /// Whether the grip's drag was running last frame.
    bool dragging{false};
    /// Where the pointer held the element: the pointer minus the element's corner at the press.
    Vec2 grab{};
    /// The element's rectangle on the drag's last frame, which a release returns.
    Rect dragged{};
    /// The finger that drags (Finger::id); none while the mouse drags.
    std::optional<std::int64_t> finger;
};

/// Where a dragged element may go. `area` is the window the element snaps in, the same area
/// its placement is tied to; `bounds` keeps it inside, such as `area` below a toolbar.
/// `margin` and `snap` are in panel pixels: a drop whose near edge, far edge or center comes
/// within `snap` of the line `margin` inside `area`'s edge, or of `area`'s middle, snaps to it
/// (snapped_drop()).
struct GripArea {
    Rect area{};
    Rect bounds{};
    float margin{0};
    float snap{12};
};

/// What a grip did this frame.
struct GripDrag {
    /// Where the element is this frame: its dragged, snapped and kept-inside rectangle while
    /// held and on the release, the `element` passed in otherwise. Draw the element here.
    Rect element{};
    /// The grip's rectangle (grip_rect() of `element`).
    Rect grip{};
    /// The grip holds the pointer: from the frame the left button (or a finger) went down on
    /// it until the frame before its release. A press it holds is taken: keep it from the
    /// world, so it never shoots or moves the player.
    bool held{false};
    /// The drag ended this frame; `element` is where it was dropped. Turn it into a placement
    /// (placement_of() in `GripArea::area` at the frame's scale) and save it.
    bool released{false};
};

/// The grip's rectangle for an element at `element`: a square of the theme's row height at
/// the frame's scale, its top at the element's top, just left of the element, or just inside
/// its left edge when `area` leaves no room on the left.
Rect grip_rect(const Frame &frame, Rect element, Rect area);

/// A grip that moves the element at `element`, registered with `card`. A press on the grip
/// takes the pointer (Frame::activate()) and, while the button stays down, the element follows
/// the pointer by the point it was grabbed at, snapped in `area.area` by snapped_drop() and
/// kept inside `area.bounds` by kept_inside(). On the frame the button goes up, `released` is
/// true with the dropped rectangle. A press beside the grip moves nothing and is not taken. A
/// finger that goes down on the grip drags as the mouse does, until it goes up; a tap within
/// one frame is taken for that frame and moves nothing. Drawn in the kit's control look with
/// a dotted sign, lit while the pointer is over it or the drag runs.
GripDrag grip(Frame &frame, GripState &state, Rect element, const GripArea &area, std::string_view card);

/// The rectangle of title-row button `slot` of a panel at `panel`: a square of the theme's
/// row height at the frame's scale (the title bar of panel()) in the panel's top right corner,
/// slot 0 rightmost and each next slot one square to its left.
Rect title_button_rect(const Frame &frame, Rect panel, int slot);

/// A small button with `glyph` (such as `-`, `+` or an opacity's figure) in title-row slot
/// `slot` of a panel at `panel`, a button() over title_button_rect(). Returns true on the frame
/// the left button goes down on it, and takes that press: widgets called after it this frame,
/// such as the panel's map, do not see the pointer until the button is released. Call it
/// before the widgets under it.
bool title_button(Frame &frame, Rect panel, int slot, std::string_view glyph, std::string_view card);

} // namespace kinetra::ui
