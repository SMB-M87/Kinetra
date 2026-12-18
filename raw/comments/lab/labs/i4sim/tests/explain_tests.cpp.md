# Comments of labs/i4sim/tests/explain_tests.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/explain_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests of i4sim's explain cards (labs/i4sim/docs/cards.md): the
````

Before: `#include "../src/cards.h"`

## Line 2

````cpp
// blueprint screen and a running blueprint, with every layer, section and traffic policy on,
````

Before: `#include "../src/cards.h"`

## Line 3

````cpp
// a mover and a producer inspected and the settings panel open, show nothing without a card;
````

Before: `#include "../src/cards.h"`

## Line 4

````cpp
// a first start shows neither a tour nor a hint strip.
````

Before: `#include "../src/cards.h"`

## Line 38

````cpp
/// The center of the `?` button, in the toolbar's help cell right of SETTINGS.
````

Before: `constexpr Vec2 help_button{kinetra::SettingsOverlay::settings_button_right + 12, 12};`

## Line 49

````cpp
/// Every element the last frame of `session` showed without a card of i4sim's.
````

Before: `std::size_t unexplained(const kinetra_lab::Session &session) {`

## Line 58

````cpp
/// How many screen elements, not world objects, of the last frame of `session` carry `card`:
````

Before: `std::size_t count_shown(const kinetra_lab::Session &session, std::string_view card) {`

## Line 59

````cpp
/// a debug menu row has one.
````

Before: `std::size_t count_shown(const kinetra_lab::Session &session, std::string_view card) {`

## Line 67

````cpp
/// Whether the last frame of `session` showed an element, or a world object, with `card`.
````

Before: `bool shows(const kinetra_lab::Session &session, std::string_view card) {`

## Line 80

````cpp
/// Clicks the `nth` screen element with `card` in the last frame of `session`, then moves the
````

Before: `void click_card(kinetra_lab::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 81

````cpp
/// pointer away.
````

Before: `void click_card(kinetra_lab::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 99

````cpp
/// Where on screen the first world object with a card starting with `prefix` lies, away from
````

Before: `std::optional<Vec2> world_point(const kinetra_lab::Session &session, const kinetra::Camera2D &camera,`

## Line 100

````cpp
/// the debug menu on the left and the RUN button; none when there is none.
````

Before: `std::optional<Vec2> world_point(const kinetra_lab::Session &session, const kinetra::Camera2D &camera,`

## Line 112

````cpp
// Not under the RUN button in the middle of the screen, which takes a click itself.
````

Before: `if (screen.x > 500 && screen.x < camera.viewport.x - 20 && screen.y > 60 &&`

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

## Line 151

````cpp
/// Switches DEBUG MODE in the settings panel of `session`, which Control opens and closes, and
````

Before: `void toggle_debug_mode(kinetra_lab::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 152

````cpp
/// rests the pointer at `rest`.
````

Before: `void toggle_debug_mode(kinetra_lab::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 155

````cpp
// A panel with the same rows lays them out where the session's panel does.
````

Before: `bool statistics{}, debug{}, frame_times{};`

## Line 170

````cpp
// namespace
````

Before: `TEST_CASE("the blueprint screen shows nothing without an explain card") {`

## Line 177

````cpp
// The first page: showcase scenes, which come first.
````

Before: `CHECK(shows(*session, "i4sim.screen.scene"));`

## Line 182

````cpp
// Left from the first card wraps to the last page, of blueprints.
````

Before: `input.tap(Key::left);`

## Line 205

````cpp
// The debug menu, then every section in turn.
````

Before: `if (!shows(*session, "i4sim.menu.panel")) {`

## Line 213

````cpp
// Each section with one of its rows, which shows while it is open.
````

Before: `for (const auto &[section, row] : {std::pair{"i4sim.menu.simulation", "i4sim.menu.running"},`

## Line 223

````cpp
// Every layer on, with its parts: HEATMAP and CONTACT SHAPES start off.
````

Before: `REQUIRE(shows(*session, "i4sim.layer.grid"));`

## Line 235

````cpp
// Every traffic policy on, and Reciprocal, so every counter of the HUD shows.
````

Before: `click_card(*session, input, camera, "i4sim.menu.motion");`

## Line 239

````cpp
// The list after its heading: IMPROVED, ORIGINAL, RVO, RECIPROCAL.
````

Before: `click_card(*session, input, camera, "i4sim.menu.profile", 4);`

## Line 254

````cpp
// A mover inspected, a producer inspected and blocked.
````

Before: `const auto mover = world_point(*session, camera, "i4sim.object.mover");`

## Line 268

````cpp
// The frame-time graph and the settings panel.
````

Before: `input.move_to({640, 790}).tap(Key::control);`

## Line 272

````cpp
// The `?` button hides with the toolbar while the panel is open (#936).
````

Before: `CHECK_FALSE(shows(*session, "i4sim.hud.help"));`

## Line 278

````cpp
/// The rectangle of the first screen element with `card` in the last frame of `session`.
````

Before: `std::optional<kinetra::ui::Rect> rect_of(const kinetra_lab::Session &session, std::string_view card) {`

## Line 306

````cpp
// `?` turns explain mode on and starts nothing else.
````

Before: `input.move_to(help_button).click();`

## Line 311

````cpp
// At most the card explain mode shows, never a tour's step with its buttons.
````

Before: `CHECK(count_shown(*session, "i4sim.object.floor") <= 1);`

## Line 331

````cpp
// Every layer on, so its parts list too.
````

Before: `for (const auto &row : controller.menu())`

## Line 347

````cpp
// A large, a phone-landscape and a portrait window, with a scene's description.
````

Before: `for (const Vec2 viewport : {Vec2{1280, 800}, Vec2{844, 390}, Vec2{390, 844}}) {`

## Line 355

````cpp
// The mouse rests away from the origin, where an empty frame would put the pointer.
````

Before: `input.move_to({viewport.x / 2, 30});`

## Line 359

````cpp
// A first touch shows the controls from the next frame.
````

Before: `input.touch_tap(1, {viewport.x / 2, 30});`

## Line 373

````cpp
// The HUD's own text stays on screen.
````

Before: `CHECK(entry.rect.corner.x >= 0);`

## Line 379

````cpp
// A key hides them again.
````

Before: `input.tap(Key::w);`

## Line 435

````cpp
// The world position of a producer, which a tap selects: the HUD then shows its line.
````

Before: `std::optional<Vec2> producer;`

## Line 447

````cpp
// Moves the camera so that the producer lies at screen point `at`, then taps there.
````

Before: `const auto tap_producer_at = [&](Vec2 at) {`

## Line 456

````cpp
// The debug menu, through its keys.
````

Before: `input.tap(Key::shift).tap(Key::control);`

## Line 466

````cpp
// The inspector, of a mover selected by a click; with the menu closed it sits top right.
````

Before: `input.tap(Key::shift).tap(Key::control);`

## Line 547

````cpp
// A showcase scene whose movers form passing plans within seconds.
````

Before: `const auto blueprint = catalog / "showcase" / "predictive-passing.json";`

## Line 549

````cpp
// The run without a window: one tick at a time, every event with the tick it was recorded at.
````

Before: `i4sim::Simulation reference(i4sim::load_blueprint(blueprint), 42);`

## Line 570

````cpp
// Several ticks per frame at 200 updates a second, about 2000 in all.
````

Before: `run(*session, input, camera, 600);`
