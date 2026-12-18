# Comments of tests/launcher_tests.cpp

Raw material, not published: the comments removed from `tests/launcher_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for the launcher library (include/kinetra/runtime/launcher.h): menu paging
````

Before: `#include <kinetra/runtime/debug_menu.h>`

## Line 2

````cpp
// and configuration, the error panel over the menu (error_view.h), SessionHost transitions, and
````

Before: `#include <kinetra/runtime/debug_menu.h>`

## Line 3

````cpp
// debug-menu actions, stepper buttons and typed numbers. The loops that need a window are
````

Before: `#include <kinetra/runtime/debug_menu.h>`

## Line 4

````cpp
// covered by runtime_tests.cpp.
````

Before: `#include <kinetra/runtime/debug_menu.h>`

## Line 25

````cpp
/// Session that records the input and time of its last advance, and counts destruction.
````

Before: `struct TestSession : Session {`

## Line 38

````cpp
/// What the session asks of its host after an advance.
````

Before: `SessionRequest asked{SessionRequest::none};`

## Line 42

````cpp
// namespace
````

Before: `namespace {`

## Line 45

````cpp
/// The center of slot `slot` of the menu's page in `viewport`, where a click picks that card.
````

Before: `Vec2 card_point(const LaunchMenu &menu, Vec2 viewport, std::size_t slot) {`

## Line 49

````cpp
/// A one-pixel still, so a card has a picture.
````

Before: `std::shared_ptr<const RgbaImage> still() {`

## Line 54

````cpp
// namespace
````

Before: `TEST_CASE("a configurable application asks for its configuration before launching") {`

## Line 78

````cpp
// A pointer that the session left over another card keeps the focus until it moves.
````

Before: `menu.show_configurations({1, 1});`

## Line 100

````cpp
/// A lab with three configurations in pages: a folder of two, a card that only informs, and the
````

Before: `LaunchChoice paged_lab() {`

## Line 101

````cpp
/// third on the configuration page itself, as Evo's habitats, schools and open world are.
````

Before: `LaunchChoice paged_lab() {`

## Line 118

````cpp
// namespace
````

Before: `TEST_CASE("entries arrange an application's configurations in pages that open, start or inform") {`

## Line 225

````cpp
// The cards of a page do not overlap, and lie under the top bar.
````

Before: `if (row < MenuLayout::page_size) {`

## Line 261

````cpp
// Still over the overlay where it covers the next card: the overlay stays.
````

Before: `const Vec2 over_next{parts->panel.right() - 2, parts->panel.center().y};`

## Line 379

````cpp
// A long path before the reason, as the blueprint loader writes it.
````

Before: `std::string message;`

## Line 413

````cpp
// A touchpad sends fractions of a notch every frame; they add up to whole lines.
````

Before: `double first = 0;`

## Line 451

````cpp
// Long enough to cover the whole window, EXIT in the top bar too.
````

Before: `std::string error;`

## Line 490

````cpp
// A message long enough to cover every card.
````

Before: `std::string error;`

## Line 504

````cpp
// Off the overlay that the focus shows, onto the last card.
````

Before: `menu.update(`

## Line 568

````cpp
// 960 x 540 is the window of SMB-M87/Kinetra-Lab#958, where hovering the card beside `<` and
````

Before: `for (const Vec2 viewport : {Vec2{960, 540}, Vec2{1280, 720}, Vec2{1280, 800}}) {`

## Line 569

````cpp
// clicking `<` started the card.
````

Before: `for (const Vec2 viewport : {Vec2{960, 540}, Vec2{1280, 720}, Vec2{1280, 800}}) {`

## Line 711

````cpp
/// Session of a preview: counts its advances and records the time, input and viewport of the
````

Before: `struct PreviewSession : Session {`

## Line 712

````cpp
/// last one; asks to exit, which a preview's host ignores.
````

Before: `struct PreviewSession : Session {`

## Line 731

````cpp
// namespace
````

Before: `TEST_CASE("the overlay's selection is the configuration its card starts, none for a page or a note") {`

## Line 757

````cpp
// takes the pointer as resting
````

Before: `menu.update(device.move_to(card_point(menu, viewport, 0)).next_frame(), viewport);`

## Line 774

````cpp
// Its own factory, as for a preview without tour, hints or sound.
````

Before: `one.preview = [&](Camera2D &camera, std::size_t) -> std::unique_ptr<Session> {`

## Line 815

````cpp
// Its viewport is the largest 16:9 window in 1280 x 800, the overlay picture's shape.
````

Before: `CHECK(preview->viewport.x == doctest::Approx(1280));`

## Line 819

````cpp
// The window shrinks: the preview's view follows it on its next advance.
````

Before: `camera.viewport = {640, 480};`

## Line 826

````cpp
// The focus moves on: the first preview goes before the next one is made.
````

Before: `frame(device.move_to(card_point(menu, viewport, 1)).next_frame(), 0.1);`

## Line 834

````cpp
// Off every card the overlay goes, and the preview with it.
````

Before: `frame(device.move_to({2, viewport.y - 2}).next_frame(), 0.1);`

## Line 851

````cpp
// takes seconds to build: the still stays
````

Before: `return std::make_unique<PreviewSession>(alive);`

## Line 871

````cpp
// While the session runs, no preview is made.
````

Before: `host.preview(LaunchSelection{0, 1}, 0.1, camera);`

## Line 922

````cpp
// A hover must not end the launcher: the failure keeps the still, as an opt-out does.
````

Before: `CHECK_NOTHROW(host.preview(LaunchSelection{1, 0}, 0.1, camera));`

## Line 1011

````cpp
// A click in every frame, so each step shows whether the session got the frame's input.
````

Before: `const auto click = [&] { return pointer.click().next_frame(); };`

## Line 1049

````cpp
// The scenes of a data folder: a session saves one, and later one is removed.
````

Before: `std::vector<std::string> scenes{"A", "B"};`

## Line 1149

````cpp
// Down to MAZE, the second card of HABITATS.
````

Before: `menu.show_configurations({1, 1});`

## Line 1164

````cpp
// HABITATS starts OPEN now instead of opening a page: the page below it is gone.
````

Before: `auto flat = paged_lab();`

## Line 1175

````cpp
// Without entries the configuration keeps its index where it still exists.
````

Before: `menu.show_configurations({1, 3});`

## Line 1182

````cpp
// Without configurations the pages close on the application's card.
````

Before: `menu.replace_choice(1, {"LAB", "NOW PLAIN", {}, 0});`

## Line 1191

````cpp
// Back to pages: the path starts at the card of the configuration.
````

Before: `menu.replace_choice(1, paged_lab());`

## Line 1290

````cpp
// LAB remembers its last configuration, W; then the menu goes to PAGED's page, on B.
````

Before: `menu.show_configurations({1, 3});`

## Line 1303

````cpp
// On the list, LAB shows its new description and its remembered W clamps to Y.
````

Before: `CHECK_FALSE(press(Key::m));`

## Line 1365

````cpp
/// A menu that shows, with the entries it is tested with.
````

Before: `struct Menu {`

## Line 1369

````cpp
/// The mouse of the case: one device, so each click follows from the frame before it.
````

Before: `SyntheticInput device;`

## Line 1372

````cpp
/// Clicks panel position `point`, in panel pixels from the menu's top-left corner in a
````

Before: `bool click_at(Vec2 point) { return click_screen(debug.screen_point(menu_viewport, point)); }`

## Line 1373

````cpp
/// 1280 × 800 viewport; returns whether the menu captured it.
````

Before: `bool click_at(Vec2 point) { return click_screen(debug.screen_point(menu_viewport, point)); }`

## Line 1375

````cpp
/// Clicks row `row` at panel x coordinate `x`; returns whether the menu captured it.
````

Before: `bool click(float x, std::size_t row = 0) { return click_screen(debug.row_point(menu_viewport, row, x)); }`

## Line 1377

````cpp
/// Clicks screen position `point`; returns whether the menu captured it.
````

Before: `bool click_screen(Vec2 point) {`

## Line 1383

````cpp
// namespace
````

Before: `TEST_CASE("a debug menu action runs and captures the click") {`

## Line 1495

````cpp
// The gap between the buttons is split between them, and the [+] zone runs to the edge.
````

Before: `const float gap_left = DebugMenu::decrease_left + DebugMenu::stepper_width;`

## Line 1515

````cpp
// Without a [-] button its zone is part of the row.
````

Before: `menu.click(DebugMenu::decrease_left + 1);`

## Line 1538

````cpp
/// A menu with a row that takes a typed number, `typed`, below a row without one, and the
````

Before: `struct TypingMenu {`

## Line 1539

````cpp
/// numbers it received.
````

Before: `struct TypingMenu {`

## Line 1552

````cpp
/// One frame with the pointer on `row`, typing `text` and pressing `keys`; returns
````

Before: `bool frame(std::size_t row, std::string_view text, std::initializer_list<Key> keys = {}) {`

## Line 1553

````cpp
/// whether the menu took the keyboard.
````

Before: `bool frame(std::size_t row, std::string_view text, std::initializer_list<Key> keys = {}) {`

## Line 1562

````cpp
/// One frame with the pointer outside the menu and no keys.
````

Before: `bool away() {`

## Line 1568

````cpp
// namespace
````

Before: `TEST_CASE("digits typed over a row with set apply on Enter") {`

## Line 1626

````cpp
// An opened section moved another row under the pointer.
````

Before: `menu.entries.insert(menu.entries.begin() + 1,`

## Line 1711

````cpp
/// The calls of a Runtime's FramePacer, recorded, for FrameRateSetting::apply without a
````

Before: `struct RecordedPacer {`

## Line 1712

````cpp
/// window.
````

Before: `struct RecordedPacer {`

## Line 1735

````cpp
// namespace
````

Before: `TEST_CASE("the FPS setting adopts the runtime's pacing, then passes each change on once") {`

## Line 1770

````cpp
// Twenty-two rows fit a 540-pixel window below the toolbar.
````

Before: `CHECK(32 + DebugMenu::height(22) * DebugMenu::scale({960, 540}) <= 540);`

## Line 1785

````cpp
// Three cards in a row: from the second, right and left step to the neighbours, and
````

Before: `const std::size_t selected = actions[UiAction::right].started  ? 2`

## Line 1786

````cpp
// up and down find no card above or below.
````

Before: `const std::size_t selected = actions[UiAction::right].started  ? 2`

## Line 1793

````cpp
// On the configuration page, the menu action goes back to the applications.
````

Before: `LaunchMenu nested({{"SIZED", "", {"SMALL", "LARGE"}, 0}});`
