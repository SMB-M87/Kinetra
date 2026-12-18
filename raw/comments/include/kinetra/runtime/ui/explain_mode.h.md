# Comments of include/kinetra/runtime/ui/explain_mode.h

Raw material, not published: the comments removed from `include/kinetra/runtime/ui/explain_mode.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Explain mode of the UI kit (SMB-M87/Kinetra-Lab#701): while it is on, the pointer resting on
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 3

````cpp
// something for a moment shows the card that says what it is, why, and what to try, beside the
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 4

````cpp
// pointer. Widgets register their cards themselves (runtime/ui/widgets.h); an application
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 5

````cpp
// registers world objects with explain() below, in drawing order with its widgets. After every
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 6

````cpp
// widget of the frame, the application calls explain_mode(), which looks up the top-most
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 7

````cpp
// element under the pointer and draws its card on top of everything.
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 8

````cpp
//
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 9

````cpp
// Explain mode only reads the frame's input: clicks, keys and the wheel go on to the world and
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 10

````cpp
// the widgets unchanged, so the simulation keeps running while it is on. It is switched only
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 11

````cpp
// by the `?` button, help_button() below (no key). Presentation only: nothing in the simulation
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 12

````cpp
// reads it.
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 13

````cpp
//
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 14

````cpp
// While it is on, explain_mode() also shows that it is on, with no text and no pop-up: a thin
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 15

````cpp
// border in the theme's accent around the viewport, and a small `?` badge just below and right
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 16

````cpp
// of the pointer's tip (SMB-M87/Kinetra-Lab#938). The badge is not drawn while the last device
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 17

````cpp
// was a finger, which has no resting pointer; the lit `?` button and the border say it there.
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 18

````cpp
// The indicator only draws: it registers no card and takes no input.
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 19

````cpp
//
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 20

````cpp
// unexplained() is the check that everything on screen has a card: a test runs each scene a
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 21

````cpp
// few frames and requires it to be empty.
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 35

````cpp
/// How long, in seconds, the pointer rests on one element before its card shows.
````

Before: `inline constexpr double explain_delay = 0.4;`

## Line 37

````cpp
/// The width of a shown card, in panel pixels (multiplied by the frame's scale).
````

Before: `inline constexpr float explain_card_width = 260;`

## Line 39

````cpp
/// Distance in panel pixels from the pointer to the shown card's nearest corner; while the `?`
````

Before: `inline constexpr float explain_card_offset = 16;`

## Line 40

````cpp
/// badge shows, the card moves explain_mark_size further, so it never covers the badge.
````

Before: `inline constexpr float explain_card_offset = 16;`

## Line 42

````cpp
/// The width of the border around the viewport while explain mode is on, in panel pixels.
````

Before: `inline constexpr float explain_border_width = 2;`

## Line 44

````cpp
/// The side of the `?` badge beside the pointer, in panel pixels.
````

Before: `inline constexpr float explain_mark_size = 14;`

## Line 46

````cpp
/// Distance in panel pixels from the pointer's tip to the `?` badge's nearest corner, right and
````

Before: `inline constexpr Vec2 explain_mark_offset{10, 14};`

## Line 47

````cpp
/// down, clear of the arrow of most pointers.
````

Before: `inline constexpr Vec2 explain_mark_offset{10, 14};`

## Line 50

````cpp
/// What lasts of explain mode from frame to frame; the caller keeps one per screen. Starts off.
````

Before: `struct ExplainModeState {`

## Line 52

````cpp
/// Whether explain mode is on; the `?` button turns it over.
````

Before: `bool on{};`

## Line 54

````cpp
/// The card id of the element under the pointer last frame; empty for none. The rest is
````

Before: `std::string resting{};`

## Line 55

````cpp
/// counted per card id: moving onto another element with the same card keeps it.
````

Before: `std::string resting{};`

## Line 57

````cpp
/// How long the pointer has rested on elements with that card, this frame included, in
````

Before: `double rested{};`

## Line 58

````cpp
/// seconds.
````

Before: `double rested{};`

## Line 60

````cpp
/// The overlay actions of the last frame explain_mode() saw, for the device that acted
````

Before: `Actions<> actions{};`

## Line 61

````cpp
/// last: a finger hides the `?` badge until the mouse or a key acts again.
````

Before: `Actions<> actions{};`

## Line 65

````cpp
/// Where explain mode's indicator goes, in logical screen pixels.
````

Before: `struct ExplainIndicator {`

## Line 67

````cpp
/// The border: top, bottom, left and right, inside the viewport's edge.
````

Before: `std::array<Rect, 4> border{};`

## Line 69

````cpp
/// The `?` badge; empty (zero size) when it is not drawn.
````

Before: `Rect mark{};`

## Line 73

````cpp
/// The indicator of explain mode for a viewport of `viewport` pixels, at the frame's `scale`:
````

Before: `ExplainIndicator explain_indicator(Vec2 viewport, Vec2 pointer, float scale, Device device);`

## Line 74

````cpp
/// the border explain_border_width panel pixels wide (at least one pixel), and the `?` badge
````

Before: `ExplainIndicator explain_indicator(Vec2 viewport, Vec2 pointer, float scale, Device device);`

## Line 75

````cpp
/// explain_mark_offset beyond `pointer`, flipped to the pointer's other side where the viewport
````

Before: `ExplainIndicator explain_indicator(Vec2 viewport, Vec2 pointer, float scale, Device device);`

## Line 76

````cpp
/// ends on that axis. No badge while `device` is Device::touch or `pointer` is outside the
````

Before: `ExplainIndicator explain_indicator(Vec2 viewport, Vec2 pointer, float scale, Device device);`

## Line 77

````cpp
/// viewport, such as the launcher's `{-1, -1}` for "no pointer".
````

Before: `ExplainIndicator explain_indicator(Vec2 viewport, Vec2 pointer, float scale, Device device);`

## Line 80

````cpp
/// What explain_mode() showed this frame: the card and where it was drawn, or a null card.
````

Before: `struct ExplainShown {`

## Line 86

````cpp
/// Registers a world object with `card`: `shape` in world units, as convex_shape() of
````

Before: `inline void explain(Frame &frame, const ConvexShape &shape, std::string_view card) {`

## Line 87

````cpp
/// simulation/geometry.h gives it for a body (its core in either winding). Call it where the
````

Before: `inline void explain(Frame &frame, const ConvexShape &shape, std::string_view card) {`

## Line 88

````cpp
/// object is drawn, in drawing order with the widgets.
````

Before: `inline void explain(Frame &frame, const ConvexShape &shape, std::string_view card) {`

## Line 93

````cpp
/// Whether `entry` of `registry` lies under `pointer` (logical screen pixels): a widget when its
````

Before: `bool explains_point(const ExplainRegistry &registry, const ExplainEntry &entry, Vec2 pointer,`

## Line 94

````cpp
/// rectangle contains the pointer, a world object when its shape contains the world point that
````

Before: `bool explains_point(const ExplainRegistry &registry, const ExplainEntry &entry, Vec2 pointer,`

## Line 95

````cpp
/// `camera` shows at the pointer (edges included). A pointer outside `camera.viewport`, such as
````

Before: `bool explains_point(const ExplainRegistry &registry, const ExplainEntry &entry, Vec2 pointer,`

## Line 96

````cpp
/// the launcher's `{-1, -1}` for "no pointer", is over no world object.
````

Before: `bool explains_point(const ExplainRegistry &registry, const ExplainEntry &entry, Vec2 pointer,`

## Line 100

````cpp
/// The top-most entry of `registry` under `pointer`, the last one registered; null for none.
````

Before: `const ExplainEntry *explained_at(const ExplainRegistry &registry, Vec2 pointer, const Camera2D &camera);`

## Line 101

````cpp
/// `camera` is the camera the world was drawn with this frame.
````

Before: `const ExplainEntry *explained_at(const ExplainRegistry &registry, Vec2 pointer, const Camera2D &camera);`

## Line 104

````cpp
/// Every entry of `registry` that has no card: drawn with no card id at all, or with one that
````

Before: `std::vector<ExplainEntry> unexplained(const ExplainRegistry &registry, const CardCatalog &catalog);`

## Line 105

````cpp
/// `catalog` does not hold. In drawing order; empty when everything on screen is explained.
````

Before: `std::vector<ExplainEntry> unexplained(const ExplainRegistry &registry, const CardCatalog &catalog);`

## Line 108

````cpp
/// The body of `card` for the card widget: what, why and "Try: " what to try, one paragraph
````

Before: `std::string card_body(const ExplainCard &card);`

## Line 109

````cpp
/// each with a blank line between them, the empty ones left out.
````

Before: `std::string card_body(const ExplainCard &card);`

## Line 112

````cpp
/// Explain mode for one frame; call it after every widget and world object of the frame. While
````

Before: `ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,`

## Line 113

````cpp
/// `state.on`, finds the top-most element under the pointer; once the pointer has rested on
````

Before: `ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,`

## Line 114

````cpp
/// elements with the same card id for explain_delay seconds, counting this frame's `elapsed`
````

Before: `ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,`

## Line 115

````cpp
/// seconds, draws its card from `catalog` beside the pointer, kept inside `camera.viewport` (a
````

Before: `ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,`

## Line 116

````cpp
/// taller card is cut to it), and returns it. Then, on top of everything, draws the indicator
````

Before: `ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,`

## Line 117

````cpp
/// of explain_indicator() for `camera.viewport`; the card keeps clear of its badge, except where
````

Before: `ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,`

## Line 118

````cpp
/// the viewport is too small to hold both. Shows nothing for an element without a card in
````

Before: `ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,`

## Line 119

````cpp
/// `catalog`, and while off, which also forgets the resting element. Consumes no input.
````

Before: `ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,`

## Line 123

````cpp
/// The `?` button over `rect`: the help icon, lit while the pointer is over it or explain mode
````

Before: `bool help_button(Frame &frame, Rect rect, ExplainModeState &explain, std::string_view card);`

## Line 124

````cpp
/// is on. A press turns explain mode over. Returns true on the frame of the press.
````

Before: `bool help_button(Frame &frame, Rect rect, ExplainModeState &explain, std::string_view card);`

## Line 127

````cpp
// namespace kinetra::ui
````
