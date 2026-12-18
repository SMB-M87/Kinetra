# Comments of include/kinetra/runtime/ui/grip.h

Raw material, not published: the comments removed from `include/kinetra/runtime/ui/grip.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Grips and title-row buttons of the UI kit (SMB-M87/Kinetra-Lab#943): a player moves a HUD
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 3

````cpp
// element in play by the small grip beside it, without an edit mode, and minimizes or fades
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 4

````cpp
// a panel by small square buttons in its title row. Window geometry and input only: the
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 5

````cpp
// element's rectangle, the area, the snap and the cards are the caller's, and the caller
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 6

````cpp
// turns a released drag into a placement (view/ui/placement.h) and keeps it.
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 16

````cpp
/// What a grip keeps from frame to frame; the caller owns one per grip. A new one holds no
````

Before: `struct GripState {`

## Line 17

````cpp
/// drag.
````

Before: `struct GripState {`

## Line 19

````cpp
/// Whether the grip's drag was running last frame.
````

Before: `bool dragging{false};`

## Line 21

````cpp
/// Where the pointer held the element: the pointer minus the element's corner at the press.
````

Before: `Vec2 grab{};`

## Line 23

````cpp
/// The element's rectangle on the drag's last frame, which a release returns.
````

Before: `Rect dragged{};`

## Line 25

````cpp
/// The finger that drags (Finger::id); none while the mouse drags.
````

Before: `std::optional<std::int64_t> finger;`

## Line 29

````cpp
/// Where a dragged element may go. `area` is the window the element snaps in, the same area
````

Before: `struct GripArea {`

## Line 30

````cpp
/// its placement is tied to; `bounds` keeps it inside, such as `area` below a toolbar.
````

Before: `struct GripArea {`

## Line 31

````cpp
/// `margin` and `snap` are in panel pixels: a drop whose near edge, far edge or center comes
````

Before: `struct GripArea {`

## Line 32

````cpp
/// within `snap` of the line `margin` inside `area`'s edge, or of `area`'s middle, snaps to it
````

Before: `struct GripArea {`

## Line 33

````cpp
/// (snapped_drop()).
````

Before: `struct GripArea {`

## Line 41

````cpp
/// What a grip did this frame.
````

Before: `struct GripDrag {`

## Line 43

````cpp
/// Where the element is this frame: its dragged, snapped and kept-inside rectangle while
````

Before: `Rect element{};`

## Line 44

````cpp
/// held and on the release, the `element` passed in otherwise. Draw the element here.
````

Before: `Rect element{};`

## Line 46

````cpp
/// The grip's rectangle (grip_rect() of `element`).
````

Before: `Rect grip{};`

## Line 48

````cpp
/// The grip holds the pointer: from the frame the left button (or a finger) went down on
````

Before: `bool held{false};`

## Line 49

````cpp
/// it until the frame before its release. A press it holds is taken: keep it from the
````

Before: `bool held{false};`

## Line 50

````cpp
/// world, so it never shoots or moves the player.
````

Before: `bool held{false};`

## Line 52

````cpp
/// The drag ended this frame; `element` is where it was dropped. Turn it into a placement
````

Before: `bool released{false};`

## Line 53

````cpp
/// (placement_of() in `GripArea::area` at the frame's scale) and save it.
````

Before: `bool released{false};`

## Line 57

````cpp
/// The grip's rectangle for an element at `element`: a square of the theme's row height at
````

Before: `Rect grip_rect(const Frame &frame, Rect element, Rect area);`

## Line 58

````cpp
/// the frame's scale, its top at the element's top, just left of the element, or just inside
````

Before: `Rect grip_rect(const Frame &frame, Rect element, Rect area);`

## Line 59

````cpp
/// its left edge when `area` leaves no room on the left.
````

Before: `Rect grip_rect(const Frame &frame, Rect element, Rect area);`

## Line 62

````cpp
/// A grip that moves the element at `element`, registered with `card`. A press on the grip
````

Before: `GripDrag grip(Frame &frame, GripState &state, Rect element, const GripArea &area, std::string_view card);`

## Line 63

````cpp
/// takes the pointer (Frame::activate()) and, while the button stays down, the element follows
````

Before: `GripDrag grip(Frame &frame, GripState &state, Rect element, const GripArea &area, std::string_view card);`

## Line 64

````cpp
/// the pointer by the point it was grabbed at, snapped in `area.area` by snapped_drop() and
````

Before: `GripDrag grip(Frame &frame, GripState &state, Rect element, const GripArea &area, std::string_view card);`

## Line 65

````cpp
/// kept inside `area.bounds` by kept_inside(). On the frame the button goes up, `released` is
````

Before: `GripDrag grip(Frame &frame, GripState &state, Rect element, const GripArea &area, std::string_view card);`

## Line 66

````cpp
/// true with the dropped rectangle. A press beside the grip moves nothing and is not taken. A
````

Before: `GripDrag grip(Frame &frame, GripState &state, Rect element, const GripArea &area, std::string_view card);`

## Line 67

````cpp
/// finger that goes down on the grip drags as the mouse does, until it goes up; a tap within
````

Before: `GripDrag grip(Frame &frame, GripState &state, Rect element, const GripArea &area, std::string_view card);`

## Line 68

````cpp
/// one frame is taken for that frame and moves nothing. Drawn in the kit's control look with
````

Before: `GripDrag grip(Frame &frame, GripState &state, Rect element, const GripArea &area, std::string_view card);`

## Line 69

````cpp
/// a dotted sign, lit while the pointer is over it or the drag runs.
````

Before: `GripDrag grip(Frame &frame, GripState &state, Rect element, const GripArea &area, std::string_view card);`

## Line 72

````cpp
/// The rectangle of title-row button `slot` of a panel at `panel`: a square of the theme's
````

Before: `Rect title_button_rect(const Frame &frame, Rect panel, int slot);`

## Line 73

````cpp
/// row height at the frame's scale (the title bar of panel()) in the panel's top right corner,
````

Before: `Rect title_button_rect(const Frame &frame, Rect panel, int slot);`

## Line 74

````cpp
/// slot 0 rightmost and each next slot one square to its left.
````

Before: `Rect title_button_rect(const Frame &frame, Rect panel, int slot);`

## Line 77

````cpp
/// A small button with `glyph` (such as `-`, `+` or an opacity's figure) in title-row slot
````

Before: `bool title_button(Frame &frame, Rect panel, int slot, std::string_view glyph, std::string_view card);`

## Line 78

````cpp
/// `slot` of a panel at `panel`, a button() over title_button_rect(). Returns true on the frame
````

Before: `bool title_button(Frame &frame, Rect panel, int slot, std::string_view glyph, std::string_view card);`

## Line 79

````cpp
/// the left button goes down on it, and takes that press: widgets called after it this frame,
````

Before: `bool title_button(Frame &frame, Rect panel, int slot, std::string_view glyph, std::string_view card);`

## Line 80

````cpp
/// such as the panel's map, do not see the pointer until the button is released. Call it
````

Before: `bool title_button(Frame &frame, Rect panel, int slot, std::string_view glyph, std::string_view card);`

## Line 81

````cpp
/// before the widgets under it.
````

Before: `bool title_button(Frame &frame, Rect panel, int slot, std::string_view glyph, std::string_view card);`

## Line 84

````cpp
// namespace kinetra::ui
````
