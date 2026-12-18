# Comments of labs/dotio/tests/explain_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/explain_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests of Dotio's explain cards (labs/dotio/docs/cards.md): each
````

Before: `#include "../src/cards.h"`

## Line 2

````cpp
// difficulty, with every layer on, each section of the debug menu open, an enemy inspected, the
````

Before: `#include "../src/cards.h"`

## Line 3

````cpp
// ghost camera and the settings panel open, shows nothing without a card; a seeded run shows
````

Before: `#include "../src/cards.h"`

## Line 4

````cpp
// every AI state's card; a first start shows neither a tour nor a hint strip; every row of the
````

Before: `#include "../src/cards.h"`

## Line 5

````cpp
// debug menu has a card.
````

Before: `#include "../src/cards.h"`

## Line 35

````cpp
/// Where the pointer rests between clicks: over the world, away from the panels.
````

Before: `constexpr Vec2 rest{900, 300};`

## Line 45

````cpp
/// Every element the last frame of `session` showed without a card of Dotio's.
````

Before: `std::size_t unexplained(const kinetra_lab::Session &session) {`

## Line 54

````cpp
/// How many screen elements, not world objects, of the last frame of `session` carry `card`:
````

Before: `std::size_t count_shown(const kinetra_lab::Session &session, std::string_view card) {`

## Line 55

````cpp
/// a debug menu row has one.
````

Before: `std::size_t count_shown(const kinetra_lab::Session &session, std::string_view card) {`

## Line 63

````cpp
/// Whether the last frame of `session` showed an element, or a world object, with `card`.
````

Before: `bool shows(const kinetra_lab::Session &session, std::string_view card) {`

## Line 76

````cpp
/// Clicks the `nth` screen element with `card` in the last frame of `session`, then moves the
````

Before: `void click_card(kinetra_lab::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 77

````cpp
/// pointer away.
````

Before: `void click_card(kinetra_lab::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 95

````cpp
/// Selects the active enemy nearest the player for the inspector; false when none is active.
````

Before: `bool inspect_nearest(dotio::Application &application) {`

## Line 108

````cpp
/// The rectangle of the first screen element with `card` in the last frame of `session`.
````

Before: `std::optional<kinetra::ui::Rect> rect_of(const kinetra_lab::Session &session, std::string_view card) {`

## Line 121

````cpp
/// The screen elements of the last frame of `session` on the toolbar's row from its left edge
````

Before: `std::vector<kinetra::ui::ExplainEntry> toolbar(const kinetra_lab::Session &session) {`

## Line 122

````cpp
/// to where the DEBUG cell ends, left to right (#939).
````

Before: `std::vector<kinetra::ui::ExplainEntry> toolbar(const kinetra_lab::Session &session) {`

## Line 134

````cpp
/// Checks that the toolbar of the last frame of `session` (toolbar()) holds the buttons with
````

Before: `void check_toolbar(const kinetra_lab::Session &session, const std::vector<std::string> &cards) {`

## Line 135

````cpp
/// `cards`, in that order, side by side and none past the DEBUG cell (#939).
````

Before: `void check_toolbar(const kinetra_lab::Session &session, const std::vector<std::string> &cards) {`

## Line 150

````cpp
// namespace
````

Before: `TEST_CASE("each difficulty shows nothing without an explain card") {`

## Line 157

````cpp
// The HUD and the world, not the end screen of a death (the end screen's own cases).
````

Before: `application.simulation().set_after_death(dotio::AfterDeath::restart);`

## Line 168

````cpp
// The debug menu, whose DEBUG button shows in Debug Mode, with every layer and its parts
````

Before: `application.debug = true;`

## Line 169

````cpp
// on and the statistics shown.
````

Before: `application.debug = true;`

## Line 193

````cpp
// An enemy inspected, then the ghost camera.
````

Before: `REQUIRE(inspect_nearest(application));`

## Line 203

````cpp
// The settings panel.
````

Before: `click_card(*session, input, camera, "dotio.settings.settings_button");`

## Line 207

````cpp
// The `?` button hides with the toolbar while the panel is open (#936).
````

Before: `CHECK_FALSE(shows(*session, "dotio.hud.help"));`

## Line 226

````cpp
// `?` turns explain mode on and starts nothing else: the world keeps running.
````

Before: `click_card(*session, input, camera, "dotio.hud.help");`

## Line 235

````cpp
// In Debug Mode with the statistics on, in a large, a phone-landscape and a portrait window.
````

Before: `for (const Vec2 viewport : {Vec2{1280, 800}, Vec2{800, 400}, Vec2{360, 640}}) {`

## Line 245

````cpp
// The mouse rests away from the origin, where an empty frame would put the pointer.
````

Before: `input.move_to({viewport.x / 2, viewport.y / 2});`

## Line 249

````cpp
// A first touch shows the sticks from the next frame.
````

Before: `input.touch_tap(1, {viewport.x / 2, viewport.y / 3});`

## Line 267

````cpp
// SETTINGS opened and closed by touch: the sticks still show, and the FIRE stick fires.
````

Before: `const auto tap = [&](std::string_view card) {`

## Line 295

````cpp
// Easy spawns enemies with one hit, so the kamikaze rule can fire; the player cannot die.
````

Before: `auto session = dotio::create_session(42, 0, std::make_shared<kinetra_lab::GuideMemory>());`

## Line 418

````cpp
// The grips and the buttons lie apart, so each card rests on its own element.
````

Before: `const auto grip = rect_of(*session, "dotio.hud.bars_grip"),`

## Line 445

````cpp
// The ticks and frames run so far, as the session counts them for the log's time.
````

Before: `std::uint64_t ticks = 0, frames = 0;`
