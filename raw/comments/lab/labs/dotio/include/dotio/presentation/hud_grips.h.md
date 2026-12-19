# Comments of labs/dotio/include/dotio/presentation/hud_grips.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/presentation/hud_grips.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The grips of Dotio's HUD (SMB-M87/Kinetra-Lab#943, mockup C): in play, without an edit mode,
````

Before: `#include "dotio/presentation/presentation.h"`

## Line 3

````cpp
// a small grip beside the small map (MAP) and one beside the bars (BARS) moves them, and an
````

Before: `#include "dotio/presentation/presentation.h"`

## Line 4

````cpp
// opacity button under the bars' grip fades the bars. The map's own buttons (minimize and
````

Before: `#include "dotio/presentation/presentation.h"`

## Line 5

````cpp
// opacity) are in its title row (press_map()). The kit's grip (kinetra/runtime/ui/grip.h) does
````

Before: `#include "dotio/presentation/presentation.h"`

## Line 6

````cpp
// the drag; this file says where the grips are, turns a drop into a HudPlaces placement and
````

Before: `#include "dotio/presentation/presentation.h"`

## Line 7

````cpp
// keeps the press from the world.
````

Before: `#include "dotio/presentation/presentation.h"`

## Line 27

````cpp
/// The explain cards of the grips and the bars' opacity button (labs/dotio/docs/cards.md).
````

Before: `inline constexpr std::string_view map_grip_card = "dotio.hud.map_grip",`

## Line 32

````cpp
/// What the HUD's grips keep from frame to frame; the session owns one. A new one holds no drag.
````

Before: `struct HudGrips {`

## Line 35

````cpp
/// Where a grip's press began and how far the pointer has gone from there since, so a
````

Before: `struct Travel {`

## Line 36

````cpp
/// press that never moved drops nothing, even where the kit snaps the element.
````

Before: `struct Travel {`

## Line 45

````cpp
/// How far, in logical pixels, a grip's pointer must go from its press before the release
````

Before: `inline constexpr float grip_dead_zone = 3;`

## Line 46

````cpp
/// drops the element: a tap or a click that shakes less than this keeps the place it had.
````

Before: `inline constexpr float grip_dead_zone = 3;`

## Line 49

````cpp
/// The elements the grips move this frame and where they may go: the small map's panel
````

Before: `struct HudGripLayout {`

## Line 50

````cpp
/// (MapLayout::corner) and the bars (HudLayout::bars_group), each none while its grip is
````

Before: `struct HudGripLayout {`

## Line 51

````cpp
/// hidden. The map's grip hides with the small map (under the large map, while the inspector
````

Before: `struct HudGripLayout {`

## Line 52

````cpp
/// shows) and while it is minimized, which folds it against a side edge; the bars' grip under
````

Before: `struct HudGripLayout {`

## Line 53

````cpp
/// the large map. The session hides both behind the settings panel.
````

Before: `struct HudGripLayout {`

## Line 56

````cpp
/// The window the elements are tied to and kept inside (hud_area(), hud_bounds()), with the
````

Before: `kinetra::ui::GripArea area{};`

## Line 57

````cpp
/// window's margin to snap to.
````

Before: `kinetra::ui::GripArea area{};`

## Line 59

````cpp
/// The panel pixels' scale, kinetra::DebugMenu::scale().
````

Before: `float scale{1};`

## Line 63

````cpp
/// The grips' layout for `places` in `viewport` at `theme`'s sizes, beside `controls` as the
````

Before: `HudGripLayout hud_grip_layout(Application &application, const kinetra::ui::Theme &theme,`

## Line 64

````cpp
/// HUD is laid out (hud_layout(), map_layout()).
````

Before: `HudGripLayout hud_grip_layout(Application &application, const kinetra::ui::Theme &theme,`

## Line 69

````cpp
/// The rectangle of the bars' opacity button: under the bars' grip, of the same size.
````

Before: `kinetra::ui::Rect bars_opacity_rect(kinetra::ui::Rect grip);`

## Line 72

````cpp
/// What the grips and the bars' opacity button did this frame.
````

Before: `struct HudPress {`

## Line 74

````cpp
/// A grip or the button holds the pointer: keep the press from the map and the world, so it
````

Before: `bool taken{};`

## Line 75

````cpp
/// never shoots, moves the player or opens the large map.
````

Before: `bool taken{};`

## Line 77

````cpp
/// `places` changed (a drop that moved an element, a press on the opacity button): save
````

Before: `bool changed{};`

## Line 78

````cpp
/// them.
````

Before: `bool changed{};`

## Line 80

````cpp
/// The fingers on a grip or on the bars' opacity button: keep them from the touch sticks,
````

Before: `std::vector<std::int64_t> fingers{};`

## Line 81

````cpp
/// while a finger elsewhere still moves and aims.
````

Before: `std::vector<std::int64_t> fingers{};`

## Line 85

````cpp
/// The grips' answer to `input` (the session's, before the map's and the world's): a drag of a
````

Before: `HudPress press_hud(Application &application, const kinetra::ui::Theme &theme, const kinetra::Input &input,`

## Line 86

````cpp
/// grip moves its element, and its release ties the element to its nearest anchor in `places`
````

Before: `HudPress press_hud(Application &application, const kinetra::ui::Theme &theme, const kinetra::Input &input,`

## Line 87

````cpp
/// (kinetra::ui::placement_of()). A press and release that moved nothing leaves `places` as it
````

Before: `HudPress press_hud(Application &application, const kinetra::ui::Theme &theme, const kinetra::Input &input,`

## Line 88

````cpp
/// was, so a click never turns an automatic place into a saved one. A press on the bars'
````

Before: `HudPress press_hud(Application &application, const kinetra::ui::Theme &theme, const kinetra::Input &input,`

## Line 89

````cpp
/// opacity button steps HudPlaces::bars' opacity (next_hud_opacity()).
````

Before: `HudPress press_hud(Application &application, const kinetra::ui::Theme &theme, const kinetra::Input &input,`

## Line 94

````cpp
/// `places` with each running drag of `grips` shown: the dragged element at its nearest anchor,
````

Before: `HudPlaces shown_places(const HudGrips &grips, const HudPlaces &places, kinetra::Vec2 viewport);`

## Line 95

````cpp
/// where render() draws it while the drag runs.
````

Before: `HudPlaces shown_places(const HudGrips &grips, const HudPlaces &places, kinetra::Vec2 viewport);`

## Line 98

````cpp
/// Draws the grips and the bars' opacity button for `places` (shown_places()) at full opacity,
````

Before: `void draw_hud_grips(kinetra::Runtime &runtime, Application &application, bool inspecting,`

## Line 99

````cpp
/// over the HUD.
````

Before: `void draw_hud_grips(kinetra::Runtime &runtime, Application &application, bool inspecting,`

## Line 103

````cpp
/// Registers the grips and the bars' opacity button with `frame` for explain mode, where
````

Before: `void explain_hud_grips(kinetra::ui::Frame &frame, Application &application, kinetra::Vec2 viewport,`

## Line 104

````cpp
/// draw_hud_grips() draws them. Draws nothing and takes no press.
````

Before: `void explain_hud_grips(kinetra::ui::Frame &frame, Application &application, kinetra::Vec2 viewport,`

## Line 109

````cpp
// namespace dotio
````
