# Comments of labs/dotio/src/presentation/hud_grips.cpp

Raw material, not published: the comments removed from `labs/dotio/src/presentation/hud_grips.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 20

````cpp
// namespace
````

Before: `HudGripLayout hud_grip_layout(Application &application, const ui::Theme &theme, Vec2 viewport,`

## Line 27

````cpp
// GripArea takes panel pixels; the HUD's margin is in logical pixels, where today's map
````

Before: `layout.area = {hud_area(viewport), hud_bounds(viewport), kinetra::hud::margin / layout.scale, 12};`

## Line 28

````cpp
// stands, so a drop beside today's place snaps back onto it.
````

Before: `layout.area = {hud_area(viewport), hud_bounds(viewport), kinetra::hud::margin / layout.scale, 12};`

## Line 51

````cpp
// Where the pointer of `state`'s drag is this frame: its finger while one drags, else the
````

Before: `const auto pointer = [&input](const ui::GripState &state) -> std::optional<Vec2> {`

## Line 52

````cpp
// mouse; none once that finger is gone.
````

Before: `const auto pointer = [&input](const ui::GripState &state) -> std::optional<Vec2> {`

## Line 61

````cpp
// A grip whose element hides lets go of its drag without a drop.
````

Before: `const auto run = [&](const std::optional<ui::Rect> &element, ui::GripState &state,`

## Line 70

````cpp
// Read before the grip: a release forgets the drag's finger.
````

Before: `const auto at = pointer(state);`

## Line 74

````cpp
// A finger that drags, or went down on the grip, is the HUD's until it lifts.
````

Before: `if (state.finger)`

## Line 84

````cpp
// A press that never left the dead zone (a click or a tap on the grip) drops nothing,
````

Before: `if (drag.released && travel.farthest >= grip_dead_zone && drag.element != *element) {`

## Line 85

````cpp
// also where the kit snapped the element, so it never saves an automatic place.
````

Before: `if (drag.released && travel.farthest >= grip_dead_zone && drag.element != *element) {`

## Line 125

````cpp
// A grip without a drag of its own draws where its element is; the session's drag is
````

Before: `if (layout.map) {`

## Line 126

````cpp
// already in `places`.
````

Before: `if (layout.map) {`

## Line 141

````cpp
// Measured at the HUD's scale, as press_hud() and draw_hud_grips() lay the grips out.
````

Before: `const kinetra::Input none{};`

## Line 154

````cpp
// namespace dotio
````
