# Comments of labs/evo/tests/application_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/application_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 32

````cpp
/// A hunter founder of a random brain, as the hand's HUNTERS takes one.
````

Before: `evo::Founder a_hunter() {`

## Line 43

````cpp
// namespace
````

Before: `TEST_CASE("the first frame fits the whole meadow in the window, above the statistics") {`

## Line 55

````cpp
// Screen Y grows downward: the meadow's lower edge leaves the footer free.
````

Before: `CHECK(low.y <= 800 - 70);`

## Line 88

````cpp
// Frames of 1/64 s at 64 UPS: the sums are exact in binary, so each frame at 1/4 runs a
````

Before: `evo::Application full(1, wanderers()), slow(1, wanderers());`

## Line 89

````cpp
// tick exactly every fourth frame.
````

Before: `evo::Application full(1, wanderers()), slow(1, wanderers());`

## Line 116

````cpp
// A step pauses the meadow and runs exactly one tick, whatever time has passed.
````

Before: `slow.time().request_step();`

## Line 122

````cpp
// A frame time that is not finite or is negative throws before it takes the queued tick.
````

Before: `slow.time().request_step();`

## Line 213

````cpp
// Released in the brain panel, after zooming in on the creature.
````

Before: `application.advance(0, {.select = application.world().creatures().front().position}, camera);`

## Line 223

````cpp
// Released by a click on empty ground.
````

Before: `application.advance(0, {.toggle_camera_lock = true}, camera);`

## Line 231

````cpp
// A user who panned took the camera: a later lock leaves it where the creature was.
````

Before: `application.advance(0, {.select = application.world().creatures().front().position}, camera);`

## Line 292

````cpp
// Two units of energy at one a second: gone within three seconds.
````

Before: `application.advance(3, {}, camera);`

## Line 297

````cpp
// The lock was taken from the overview, so the overview comes back.
````

Before: `CHECK(camera.position == overview);`

## Line 363

````cpp
// The history begins where the world stands.
````

Before: `REQUIRE(application.history().size() == 1);`

## Line 370

````cpp
// A restart is the stored world again, not a new one of its founders.
````

Before: `application.restart();`

## Line 425

````cpp
// Right of where the settings overlay's DEBUG cell ends (Kinetra's debug_button_right),
````

Before: `CHECK(bounds.min == kinetra::Vec2{136, 0});`

## Line 426

````cpp
// whether DEBUG shows or not; the `?` button sits left of DEBUG.
````

Before: `CHECK(bounds.min == kinetra::Vec2{136, 0});`

## Line 431

````cpp
// Five tools at most end at x 340 (#694, U1), which leaves the habitat's title room in the
````

Before: `CHECK(bounds.max.x <= 136 + 44 + 5 * 32);`

## Line 432

````cpp
// smallest window Evo is shown in (explain_tests.cpp); the brain panel starts below the row.
````

Before: `CHECK(bounds.max.x <= 136 + 44 + 5 * 32);`

## Line 446

````cpp
// The digit keys follow the toolbar's order.
````

Before: `CHECK(evo::tool_keys[2] == kinetra::Key::three);`

## Line 452

````cpp
/// Every tool offered, as in a settling world with a hunter founder for the hand; FOOD and
````

Before: `constexpr evo::HandToolFlags all{true, true, true, true, true}, no_camps{true, false, false, true, false},`

## Line 453

````cpp
/// DROUGHT, as in a world without camps and without one; and those with HUNTERS.
````

Before: `constexpr evo::HandToolFlags all{true, true, true, true, true}, no_camps{true, false, false, true, false},`

## Line 480

````cpp
// Equal to the input's own read for the keys and a click.
````

Before: `kinetra::SyntheticInput input;`

## Line 507

````cpp
// A right click on a button, or a left click beside the toolbar, picks nothing.
````

Before: `CHECK_FALSE(`

## Line 511

````cpp
// A cell is clickable as a whole, its inset edge included, as the settings row's are.
````

Before: `const auto edge = evo::HandToolbar::button(1).min + kinetra::Vec2{1, 1};`

## Line 517

````cpp
// The HAND label belongs to the toolbar, so a click there reaches no creature, and picks
````

Before: `const auto label = evo::HandToolbar::label();`

## Line 518

````cpp
// nothing; the `?` button left of it does not.
````

Before: `const auto label = evo::HandToolbar::label();`

## Line 552

````cpp
// The stored world alone gives the hand no hunter founder: no HUNTERS until its program gives
````

Before: `REQUIRE(settling.available_tools() == evo::HandToolFlags{true, true, true, true, false});`

## Line 553

````cpp
// the one stored with it (#910).
````

Before: `REQUIRE(settling.available_tools() == evo::HandToolFlags{true, true, true, true, false});`

## Line 569

````cpp
// The preview shows the camp a click would light, and changes nothing.
````

Before: `std::ostringstream before;`

## Line 613

````cpp
// No target, so no ring: ready wherever the pointer is.
````

Before: `for (const kinetra::Vec2 point : {kinetra::Vec2{0, 0}, kinetra::Vec2{100'000, -100'000}}) {`

## Line 636

````cpp
// While one runs, a right click changes nothing.
````

Before: `std::ostringstream before;`

## Line 645

````cpp
// The countdown rounds the seconds left up, and goes once the drought ends.
````

Before: `meadow.time().set_paused(false);`

## Line 664

````cpp
// Without a hunter founder the key picks nothing.
````

Before: `evo::Commands pick;`

## Line 683

````cpp
// Outside the walled meadow no hunter fits.
````

Before: `const auto outside = meadow.hand_preview({100'000, 0});`

## Line 697

````cpp
// The hand's founder is not the world's: no hunter rescue starts from it.
````

Before: `CHECK(std::ranges::none_of(`

## Line 703

````cpp
// A restart keeps the hand's founder.
````

Before: `meadow.restart();`

## Line 734

````cpp
// A right click where the preview is not ready changes nothing.
````

Before: `std::ostringstream before;`

## Line 756

````cpp
// A world without camps offers no STONE: picking it keeps the tool, a click drops food.
````

Before: `evo::Application meadow(1, wanderers());`

## Line 772

````cpp
// At sixty times real time a frame of a sixtieth of a second runs a simulated second.
````

Before: `std::vector<std::pair<std::uint32_t, kinetra::Vec2>> before;`

## Line 795

````cpp
// Most went farther in one frame than a body's width: what the window draws as trails.
````

Before: `CHECK(far > before.size() / 2);`

## Line 797

````cpp
// A child born in the frame had no place when it began.
````

Before: `const auto newest = application.world().creatures().back().id;`

## Line 801

````cpp
// A paused frame keeps the trails of the last frame that ran; a restart forgets them.
````

Before: `application.time().set_paused(true);`

## Line 810

````cpp
/// Each living creature's pose in `world`, by id.
````

Before: `std::map<std::uint32_t, evo::Pose> poses_of(const evo::World &world) {`

## Line 817

````cpp
// namespace
````

Before: `TEST_CASE("the window draws each creature between its last two ticks, paired by id (#652)") {`

## Line 823

````cpp
// A few ticks a frame, and a fraction of the next left over.
````

Before: `application.ups = 4 * evo::Application::real_time_ups;`

## Line 827

````cpp
// A copy of the world runs the same ticks, to know where each creature was a tick before
````

Before: `auto shadow = application.world();`

## Line 828

````cpp
// the last.
````

Before: `auto shadow = application.world();`

## Line 847

````cpp
// Born in the last tick: drawn where it is.
````

Before: `CHECK(drawn.position == creature.position);`

## Line 853

````cpp
// On the segment between its last two ticks, as far along as the clock is.
````

Before: `const auto from = earlier->second.position;`

## Line 858

````cpp
// A death before the newest creature moves every later one to a lower index.
````

Before: `for (auto id = start.begin(); id != start.end() && std::next(id) != start.end(); ++id)`

## Line 878

````cpp
// Further toward where the last tick left it, on the same line.
````

Before: `CHECK(kinetra::distance(later, creature.position) <= kinetra::distance(first, creature.position));`

## Line 891

````cpp
// A resumed run blends from where it stands, not from before the pause.
````

Before: `application.time().request_step();`

## Line 911

````cpp
// At rest it stands still; at twice the speed it turns twice as far in the same time.
````

Before: `CHECK(evo::gait_advance(0.3f, 0, radius) == 0.3f);`

## Line 917

````cpp
// It stays within a turn.
````

Before: `CHECK(std::abs(evo::gait_advance(3, 100, radius)) <= 3.1416f);`

## Line 956

````cpp
// A paused frame moves no one, and no gait.
````

Before: `application.time().set_paused(true);`

## Line 988

````cpp
// A share: never beyond a full lean either way.
````

Before: `CHECK(evo::lean_of(100, push) == 1);`

## Line 991

````cpp
// A tail swings by the angular velocity, as a share of the turn rate.
````

Before: `CHECK(evo::swing_of(0, 6) == 0);`

## Line 1005

````cpp
// Straight on: no lean, no swing, whatever came before.
````

Before: `CHECK(evo::posed(creature, settings, nullptr, {}).lean == 0);`

## Line 1014

````cpp
// Faster, or turning faster, it leans further; turning the other way, the other way.
````

Before: `creature.velocity = {3, 0};`

## Line 1023

````cpp
// A glider has no angular velocity: its turn is the change since a tick before.
````

Before: `settings.movement = evo::Movement::glide;`

## Line 1035

````cpp
// Across its facing, over a tick.
````

Before: `CHECK(glide.lean == doctest::Approx(kinetra::dot({0, 0.05f}, kinetra::perpendicular(creature.facing)) /`

## Line 1042

````cpp
// Without a pose a tick before, a glider neither leans nor swings.
````

Before: `CHECK(evo::posed(creature, settings, nullptr, {}).lean == 0);`

## Line 1047

````cpp
/// Two bodies that neither eat nor breed, deciding every tick: the first turns left at full
````

Before: `evo::Application turning(evo::Movement movement) {`

## Line 1048

````cpp
/// thrust and the second right, under `movement`.
````

Before: `evo::Application turning(evo::Movement movement) {`

## Line 1060

````cpp
// namespace
````

Before: `TEST_CASE("the window draws each creature leaning into its own turn, paired by id (#652)") {`

## Line 1067

````cpp
// Up to speed and into the turn.
````

Before: `application.ups = evo::Application::real_time_ups;`

## Line 1071

````cpp
// One tick a frame and two, each with a fraction of the next left over: the lean
````

Before: `for (const double ticks : {1.4, 2.4}) {`

## Line 1072

````cpp
// blends between the last two ticks, the earlier one known from the tick before it.
````

Before: `for (const double ticks : {1.4, 2.4}) {`

## Line 1085

````cpp
// A steady turn: the blend lies near the lean of the last tick.
````

Before: `const auto now = evo::posed(creatures[0], application.world().settings(), nullptr, {});`

## Line 1090

````cpp
// Paused, at a share of one, it is the lean of the last tick.
````

Before: `application.time().set_paused(true);`

## Line 1121

````cpp
// Stored half a minute in: its first whole minute is its second.
````

Before: `evo::testing::run(world, 30 * 60);`

## Line 1147

````cpp
// A world of pieces keeps none.
````

Before: `evo::Application pieces(3, wanderers());`
