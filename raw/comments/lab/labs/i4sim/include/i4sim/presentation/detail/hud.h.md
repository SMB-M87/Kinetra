# Comments of labs/i4sim/include/i4sim/presentation/detail/hud.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/presentation/detail/hud.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The screen-space text of an i4sim frame: statistics, messages, inspection and scene
````

Before: `#include "i4sim/controller.h"`

## Line 3

````cpp
// description, and the RUN button of a blueprint that awaits its start.
````

Before: `#include "i4sim/controller.h"`

## Line 18

````cpp
/// What the HUD shows besides the simulation's own state. The views are read during
````

Before: `struct HudContent {`

## Line 19

````cpp
/// draw_hud only.
````

Before: `struct HudContent {`

## Line 21

````cpp
/// Whether the two statistics lines at the bottom show.
````

Before: `bool statistics{true};`

## Line 23

````cpp
/// Producer to inspect, by index into the producer list.
````

Before: `std::optional<std::size_t> selected_producer;`

## Line 25

````cpp
/// One line about the scene that runs; empty for none.
````

Before: `std::string_view description;`

## Line 27

````cpp
/// A message for the operator, such as a rejected goal; empty for none.
````

Before: `std::string_view message;`

## Line 29

````cpp
/// Ticks per second the clock reached, shown before the UPS it asks for (`UPS 9800/1000000`): lower when
````

Before: `double measured_ups{};`

## Line 30

````cpp
/// the processor cannot keep up or the run is paused.
````

Before: `double measured_ups{};`

## Line 32

````cpp
/// The on-screen controls, when the session has them: while they show
````

Before: `const kinetra::ui::TouchControls<FactoryAction> *controls{};`

## Line 33

````cpp
/// (kinetra::ui::TouchControls::shown()), all the text moves between them (hud_place()).
````

Before: `const kinetra::ui::TouchControls<FactoryAction> *controls{};`

## Line 37

````cpp
/// i4sim's on-screen controls for touch: the move stick bottom left, which pans the camera;
````

Before: `kinetra::ui::TouchControls<FactoryAction> touch_controls();`

## Line 38

````cpp
/// bottom right the pause button `||` in the corner, then the restart button `R` above it.
````

Before: `kinetra::ui::TouchControls<FactoryAction> touch_controls();`

## Line 39

````cpp
/// The session's explain mode gives the controls their cards in this order: keep the two the
````

Before: `kinetra::ui::TouchControls<FactoryAction> touch_controls();`

## Line 40

````cpp
/// same.
````

Before: `kinetra::ui::TouchControls<FactoryAction> touch_controls();`

## Line 43

````cpp
/// Where the HUD's text lies across the viewport: the left edge of every line and its scale.
````

Before: `struct HudPlace {`

## Line 45

````cpp
/// Left edge of the text in screen pixels.
````

Before: `float left{};`

## Line 47

````cpp
/// Screen pixels per font pixel.
````

Before: `float scale{};`

## Line 49

````cpp
/// Width in font pixels (at scale 1) that a line may take: where the message wraps.
````

Before: `float width{};`

## Line 51

````cpp
/// The top of HUD line `line` (1 is the lowest) at this scale in `viewport`: exactly
````

Before: `float line_top(kinetra::Vec2 viewport, int line) const;`

## Line 52

````cpp
/// kinetra::hud::line_top() at kinetra::hud::text_scale.
````

Before: `float line_top(kinetra::Vec2 viewport, int line) const;`

## Line 55

````cpp
/// Where draw_hud() puts its text for `content`: at the left margin at kinetra::hud::text_scale,
````

Before: `HudPlace hud_place(kinetra::Vec2 viewport, const Simulation &simulation, const HudContent &content);`

## Line 56

````cpp
/// a line as wide as the viewport allows (kinetra::hud::line_width()). While the content's
````

Before: `HudPlace hud_place(kinetra::Vec2 viewport, const Simulation &simulation, const HudContent &content);`

## Line 57

````cpp
/// controls show, centered between the inner edges of the left corner's controls and the right
````

Before: `HudPlace hud_place(kinetra::Vec2 viewport, const Simulation &simulation, const HudContent &content);`

## Line 58

````cpp
/// corner's, and scaled down where the widest line of the statistics, the inspection and the
````

Before: `HudPlace hud_place(kinetra::Vec2 viewport, const Simulation &simulation, const HudContent &content);`

## Line 59

````cpp
/// description would not fit there.
````

Before: `HudPlace hud_place(kinetra::Vec2 viewport, const Simulation &simulation, const HudContent &content);`

## Line 62

````cpp
/// One counter of a statistics line, such as `CONTACTS 3`, and its explain card.
````

Before: `struct HudCounter {`

## Line 68

````cpp
/// HUD lines of the text above the statistics, counted from the bottom of the viewport as
````

Before: `struct HudLines {`

## Line 69

````cpp
/// kinetra::hud::line_top() counts them (1 is the lowest).
````

Before: `struct HudLines {`

## Line 71

````cpp
/// Lowest line of the message, directly above the two statistics lines.
````

Before: `int message{};`

## Line 73

````cpp
/// The inspection of the selected producer, directly above the message.
````

Before: `int inspection{};`

## Line 75

````cpp
/// The scene description, one empty line above the inspection.
````

Before: `int description{};`

## Line 79

````cpp
/// Where the HUD puts its text when the message takes `message_lines` lines (zero for none):
````

Before: `HudLines hud_lines(int message_lines);`

## Line 80

````cpp
/// the statistics keep lines 1 and 2 even when hidden, the message comes next, and the
````

Before: `HudLines hud_lines(int message_lines);`

## Line 81

````cpp
/// inspection and the description move up by its lines. Throws std::invalid_argument for a
````

Before: `HudLines hud_lines(int message_lines);`

## Line 82

````cpp
/// negative count.
````

Before: `HudLines hud_lines(int message_lines);`

## Line 85

````cpp
/// Draws the HUD inside a frame that the caller began, in logical screen pixels, in the
````

Before: `void draw_hud(kinetra::Runtime &runtime, const Simulation &simulation, const HudContent &content);`

## Line 86

````cpp
/// shared HUD style (kinetra/runtime/hud_text.h): the statistics on the two bottom lines, the
````

Before: `void draw_hud(kinetra::Runtime &runtime, const Simulation &simulation, const HudContent &content);`

## Line 87

````cpp
/// message in red directly above them, wrapped to the line's width and at most four lines, then
````

Before: `void draw_hud(kinetra::Runtime &runtime, const Simulation &simulation, const HudContent &content);`

## Line 88

````cpp
/// the inspection of the selection and the description, placed by hud_lines() and hud_place().
````

Before: `void draw_hud(kinetra::Runtime &runtime, const Simulation &simulation, const HudContent &content);`

## Line 89

````cpp
/// Reads the simulation only. Throws std::out_of_range for a selected index outside its list.
````

Before: `void draw_hud(kinetra::Runtime &runtime, const Simulation &simulation, const HudContent &content);`

## Line 92

````cpp
/// Registers with `frame`, for explain mode, what draw_hud() shows for the same content in a
````

Before: `void explain_hud(kinetra::ui::Frame &frame, kinetra::Vec2 viewport, const Simulation &simulation,`

## Line 93

````cpp
/// viewport of `viewport` logical pixels: each counter of the statistics lines as its own
````

Before: `void explain_hud(kinetra::ui::Frame &frame, kinetra::Vec2 viewport, const Simulation &simulation,`

## Line 94

````cpp
/// element (labs/i4sim/docs/cards.md, "The HUD"), the message, the producer inspection and the
````

Before: `void explain_hud(kinetra::ui::Frame &frame, kinetra::Vec2 viewport, const Simulation &simulation,`

## Line 95

````cpp
/// description.
````

Before: `void explain_hud(kinetra::ui::Frame &frame, kinetra::Vec2 viewport, const Simulation &simulation,`

## Line 98

````cpp
/// Registers the RUN button in `box`, as draw_start_button() draws it.
````

Before: `void explain_start_button(kinetra::ui::Frame &frame, kinetra::Aabb box);`

## Line 101

````cpp
/// Draws the RUN button in `box`, screen pixels from start_button(), inside a frame that
````

Before: `void draw_start_button(kinetra::Runtime &runtime, kinetra::Aabb box, bool lit);`

## Line 102

````cpp
/// the caller began: a panel with a play mark, RUN and CLICK OR SPACE in one row centered in
````

Before: `void draw_start_button(kinetra::Runtime &runtime, kinetra::Aabb box, bool lit);`

## Line 103

````cpp
/// the box (the hint left out when the box is too narrow for it), in the accent color when
````

Before: `void draw_start_button(kinetra::Runtime &runtime, kinetra::Aabb box, bool lit);`

## Line 104

````cpp
/// `lit` because the pointer is over it.
````

Before: `void draw_start_button(kinetra::Runtime &runtime, kinetra::Aabb box, bool lit);`

## Line 106

````cpp
// namespace i4sim
````
