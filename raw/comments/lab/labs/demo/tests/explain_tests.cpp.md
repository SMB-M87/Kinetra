# Comments of labs/demo/tests/explain_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/explain_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests of Demo's explain cards (labs/demo/docs/cards.md): every scene,
````

Before: `#include "demo/application.h"`

## Line 2

````cpp
// with its debug menu, inspector and settings panel, shows nothing without a card, and a first
````

Before: `#include "demo/application.h"`

## Line 3

````cpp
// start shows neither a tour nor a hint strip.
````

Before: `#include "demo/application.h"`

## Line 27

````cpp
/// The center of the `?` button, in the toolbar's help cell right of SETTINGS.
````

Before: `constexpr kinetra::Vec2 help_button{kinetra::SettingsOverlay::settings_button_right + 12, 12};`

## Line 30

````cpp
/// Every element the last frame of `session` showed without a card of Demo's.
````

Before: `std::size_t unexplained(const demo::Session &session) {`

## Line 39

````cpp
/// Whether the last frame of `session` showed an element with card `card`.
````

Before: `bool shows(const demo::Session &session, std::string_view card) {`

## Line 47

````cpp
/// Advances `session` `frames` frames with `input`'s next frame each.
````

Before: `void run(demo::Session &session, SyntheticInput &input, kinetra::Camera2D &camera, int frames = 3) {`

## Line 53

````cpp
/// The screen elements of the last frame of `session` on the toolbar's row from its left edge
````

Before: `std::vector<kinetra::ui::ExplainEntry> toolbar(const kinetra_lab::Session &session) {`

## Line 54

````cpp
/// to where the DEBUG cell ends, left to right (#939).
````

Before: `std::vector<kinetra::ui::ExplainEntry> toolbar(const kinetra_lab::Session &session) {`

## Line 66

````cpp
/// Checks that the toolbar of the last frame of `session` (toolbar()) holds the buttons with
````

Before: `void check_toolbar(const kinetra_lab::Session &session, const std::vector<std::string> &cards) {`

## Line 67

````cpp
/// `cards`, in that order, side by side and none past the DEBUG cell (#939).
````

Before: `void check_toolbar(const kinetra_lab::Session &session, const std::vector<std::string> &cards) {`

## Line 83

````cpp
/// Switches DEBUG MODE in the settings panel of `session`, which Control opens and closes, and
````

Before: `void toggle_debug_mode(demo::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 84

````cpp
/// rests the pointer at `rest`.
````

Before: `void toggle_debug_mode(demo::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 87

````cpp
// A panel with the same rows lays them out where the session's panel does.
````

Before: `bool statistics{}, debug{}, frame_times{};`

## Line 102

````cpp
// namespace
````

Before: `TEST_CASE("every scene shows nothing without an explain card") {`

## Line 115

````cpp
// An agent selected for the inspector, the debug menu shown and explain mode on.
````

Before: `bool agents = false;`

## Line 133

````cpp
// The settings panel.
````

Before: `input.tap(Key::control);`

## Line 137

````cpp
// The `?` button hides with the toolbar while the panel is open (#936).
````

Before: `CHECK_FALSE(shows(*session, "demo.hud.help"));`

## Line 174

````cpp
// A panel with the same rows lays them out where the session's panel does.
````

Before: `bool statistics{}, debug{}, frame_times{};`

## Line 210

````cpp
// `?` turns explain mode on and starts nothing else: no layer card comes up.
````

Before: `input.move_to(help_button).click();`

## Line 221

````cpp
/// The screen rectangle of the last element of `session`'s last frame with card `card`.
````

Before: `std::optional<kinetra::ui::Rect> rect_of(const demo::Session &session, std::string_view card) {`

## Line 235

````cpp
/// The player's body in `session`'s simulation.
````

Before: `const kinetra::Body &player_body(const demo::Session &session) {`

## Line 240

````cpp
// namespace
````

Before: `TEST_CASE("the touch controls have cards and clear the statistics") {`

## Line 243

````cpp
// A large, a phone-landscape and a portrait window.
````

Before: `for (const kinetra::Vec2 viewport :`

## Line 250

````cpp
// The mouse rests away from the origin, where an empty frame would put the pointer.
````

Before: `input.move_to(viewport / 2);`

## Line 256

````cpp
// A first touch shows the controls from the next frame.
````

Before: `input.touch_tap(1, {viewport.x / 2, viewport.y / 3});`

## Line 270

````cpp
// A key hides them again.
````

Before: `input.tap(Key::w);`

## Line 317

````cpp
// Two fingers in the window's middle that spread apart.
````

Before: `const kinetra::Vec2 middle = camera.viewport / 2;`
