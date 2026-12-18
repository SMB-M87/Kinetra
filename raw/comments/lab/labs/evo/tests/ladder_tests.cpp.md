# Comments of labs/evo/tests/ladder_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/ladder_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 22

````cpp
/// A world of one line, as the launcher's ONE LINE founds it, on `seed`.
````

Before: `evo::World one_line(std::uint32_t seed) {`

## Line 27

````cpp
/// A session of one line, as the launcher starts it, on `seed`.
````

Before: `evo::Application line_session(std::uint32_t seed) {`

## Line 38

````cpp
/// Runs `application` a second at a time until `done` or `seconds` of world time have passed.
````

Before: `template <typename Done>`

## Line 45

````cpp
// namespace
````

Before: `TEST_CASE("each rung has its name and its event, and no other craft is a rung") {`

## Line 56

````cpp
// A cart, a kiln, an engine or a mine is never HUT (#1007).
````

Before: `for (const auto craft : {Craft::wheel, Craft::smelting, Craft::engine, Craft::mining, Craft::fire})`

## Line 76

````cpp
// Kept apart from the ladder: the first birth's tick, and each rung's first event.
````

Before: `std::optional<std::uint64_t> first_birth;`

## Line 90

````cpp
// Seed 1 reaches CHILD, CAMP and FIRE within two minutes (findings.md, the sparse meadow).
````

Before: `for (const auto rung : {evo::Rung::child, evo::Rung::camp, evo::Rung::fire})`

## Line 100

````cpp
// The first child is generation 1; the front never goes back.
````

Before: `if (rung == evo::Rung::child)`

## Line 138

````cpp
// Night and day (#1048): hunters come only by night, none of the world's own.
````

Before: `CHECK(settings.night.on);`

## Line 167

````cpp
// Seed 1 names its founder YARA (evo::line_name()).
````

Before: `CHECK(application.selected_name() == "YARA");`

## Line 185

````cpp
// The camera stays with the founder.
````

Before: `CHECK(application.selected_name() == "YARA");`

## Line 198

````cpp
// The founder dies of age within the first two minutes on seed 1.
````

Before: `run_until(application, camera, 300, [&] { return !alive(founder); });`

## Line 230

````cpp
// A pan ends the lock; the selection stays, and nobody takes over when it ends.
````

Before: `evo::Commands pan;`

## Line 259

````cpp
// A restart founds the next seed's world, whose founder has that seed's name: seed 3's
````

Before: `CHECK(application.seed() == 4);`

## Line 260

````cpp
// founder was LENA, seed 4's is YARA.
````

Before: `CHECK(application.seed() == 4);`

## Line 270

````cpp
// Fixed names for fixed seeds: the generator (std::mt19937) and kinetra::uniform_index are
````

Before: `CHECK(evo::line_name(1) == "YARA");`

## Line 271

````cpp
// the same on every platform, so Linux, Windows and the web build give these.
````

Before: `CHECK(evo::line_name(1) == "YARA");`

## Line 298

````cpp
// A draw that leaves out a name of the list (one too few, an off-by-one) would leave it to
````

Before: `std::set<std::string_view> seen;`

## Line 299

````cpp
// no seed: over 4800 seeds, 100 for each name on average, each of the 48 appears.
````

Before: `std::set<std::string_view> seen;`

## Line 304

````cpp
// The seed wraps with the name's offset: the last seed names a founder from the list too.
````

Before: `for (const auto seed : {std::uint32_t{0}, UINT32_MAX})`

## Line 316

````cpp
// The next world has no founder named yet: the old seed's name does not show for a frame.
````

Before: `CHECK(application.line_name().empty());`

## Line 359

````cpp
// The same creatures in the same places: the name's draw took nothing from the world's streams.
````

Before: `const auto &drawn = application.world().creatures();`

## Line 370

````cpp
// The tester's cases (#1034): what the issue and the contract promise, from outside the code.
````

Before: `namespace {`

## Line 379

````cpp
/// A rung's time as the chips and pace.py show it: whole seconds.
````

Before: `long seconds_of(const evo::Application &application, evo::Rung rung) {`

## Line 387

````cpp
/// Takes up a session of one line on `seed` and returns its founder's id.
````

Before: `std::uint32_t take_up(evo::Application &application, kinetra::Camera2D &camera) {`

## Line 395

````cpp
/// Runs until the founder `ada` dies, at most ten minutes, and requires that she did.
````

Before: `void run_until_dead(evo::Application &application, kinetra::Camera2D &camera, std::uint32_t ada) {`

## Line 401

````cpp
/// Whether any creature of the world carries a name from the hand-over list's start.
````

Before: `bool handed_over(const evo::Application &application) {`

## Line 408

````cpp
// namespace
````

Before: `TEST_CASE("the window's line climbs at the times and generations the measurement gives for seed 1") {`

## Line 411

````cpp
// findings.md, night and day for one line (#1048): seed 1 of `--graduates --settle
````

Before: `auto application = line_session(1);`

## Line 412

````cpp
// --one-founder`, with its night, reaches CHILD at 5 s (gen 1), CAMP 28 s (gen 2), FIRE 87 s
````

Before: `auto application = line_session(1);`

## Line 413

````cpp
// (gen 5) and HUT 167 s (gen 7) before the first night, as without it, and FIELD at 311 s
````

Before: `auto application = line_session(1);`

## Line 414

````cpp
// (gen 13) after it (298 s without). The window gives the measurement's times.
````

Before: `auto application = line_session(1);`

## Line 496

````cpp
// Seed 1's line lives past two hand-overs to creatures without a name.
````

Before: `REQUIRE(given.size() == 2);`
