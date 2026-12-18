# Comments of labs/evo/tests/world_state_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/world_state_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// A world stored whole and restored (World::store, World::restored): it goes on tick for
````

Before: `#include "evo/open_world.h"`

## Line 2

````cpp
// tick as the stored world would have, in every habitat and with every kind of state.
````

Before: `#include "evo/open_world.h"`

## Line 30

````cpp
/// A grazers' founder of two tribes and a hunters' founder, each a random brain.
````

Before: `std::vector<evo::Founder> founders(std::uint32_t seed) {`

## Line 38

````cpp
/// Runs a world of `settings` for `before` ticks, stores and restores it, runs both for
````

Before: `void check_goes_on(const evo::WorldSettings &settings, std::uint32_t seed, int before, int after) {`

## Line 39

````cpp
/// `after` more, and checks that the two are then the same world, down to every bit.
````

Before: `void check_goes_on(const evo::WorldSettings &settings, std::uint32_t seed, int before, int after) {`

## Line 45

````cpp
// Restored, it is the world that was stored.
````

Before: `CHECK(stored(again) == text);`

## Line 56

````cpp
/// `text` with its first `from` replaced by `to`.
````

Before: `std::string changed(std::string text, const std::string &from, const std::string &to) {`

## Line 66

````cpp
// namespace
````

Before: `TEST_CASE("a stored meadow with hunters goes on as the meadow that ran on") {`

## Line 99

````cpp
// Lines that know the whole ladder, so camps, fires and what stands there come soon.
````

Before: `auto lines = founders(6);`

## Line 123

````cpp
// Creatures that walk straight on and cost nothing reach the gate soon.
````

Before: `evo::Genome ahead{};`

## Line 147

````cpp
// The world restored while the gate was closed opened it at the same tick.
````

Before: `CHECK(stored(closed) == stored(world));`

## Line 163

````cpp
// A camera far out reveals squares no creature has reached.
````

Before: `world.explore({{300, 300}, {340, 340}});`

## Line 185

````cpp
// Without food from the hand a world is written as before.
````

Before: `CHECK(stored(world).starts_with("evo-world 2\n"));`

## Line 187

````cpp
// Far out, where no creature comes, and with the food above its limit, so the open world
````

Before: `int scattered = 0;`

## Line 188

````cpp
// moves its food about while both run on.
````

Before: `int scattered = 0;`

## Line 213

````cpp
// Other rules: another habitat and size, which are the stored world's own, and another
````

Before: `evo::WorldSettings rules;`

## Line 214

````cpp
// lifespan, which is a rule.
````

Before: `evo::WorldSettings rules;`

## Line 225

````cpp
// Rules that a world refuses are refused.
````

Before: `rules.lifespan = -1;`

## Line 253

````cpp
// A file cut off in the middle of its creatures.
````

Before: `check_refused(text.substr(0, text.find("\nfood ")), "the line 'food' is missing");`

## Line 262

````cpp
// A world that does not settle takes no stone.
````

Before: `evo::World plain(evo::WorldSettings{}, 2, founders(2));`

## Line 277

````cpp
// A key the line does not name reads as zero; a key it does not know, or names twice, or a
````

Before: `CHECK(restored(changed(text, "\nhand stones 4\n", "\nhand\n"), settings).tally().hand_stones == 0);`

## Line 278

````cpp
// count that is no number, is refused.
````

Before: `CHECK(restored(changed(text, "\nhand stones 4\n", "\nhand\n"), settings).tally().hand_stones == 0);`

## Line 286

````cpp
// Version 8 names the ecology flow, version 9 either.
````

Before: `check_refused(changed(changed(text, "evo-world 9", "evo-world 8"), "\nhand stones 4\n", "\n"),`

## Line 305

````cpp
// The pack is in the stored creatures; the hand's founder is not among the world's.
````

Before: `CHECK(back.founders().size() == world.founders().size());`

## Line 325

````cpp
// Through the drought's end and on: the restored world grows as the stored one would have.
````

Before: `evo::testing::restore_and_compare(world, settings, 70, [](bool same) { REQUIRE(same); });`

## Line 328

````cpp
// After its end only the count is kept.
````

Before: `CHECK(stored(world).find("\nhand droughts 1\n") != std::string::npos);`

## Line 331

````cpp
// A drought on the line without a count of droughts no hand started is refused.
````

Before: `check_refused(changed(text, "\nhand droughts 1 drought_ticks 3000\n", "\nhand drought_ticks 3000\n"),`

## Line 359

````cpp
// A gene of a body out of its range is refused; a body of fewer genes reads with the rest
````

Before: `const auto line = text.find("\nf 1 0 0 0 ");`

## Line 360

````cpp
// at their defaults.
````

Before: `const auto line = text.find("\nf 1 0 0 0 ");`

## Line 388

````cpp
// Its bodies may drift from now on: their stream starts where a new world's would.
````

Before: `auto rules = settings;`

## Line 423

````cpp
// The founder's seven genes; the body's four alone, as step 2 wrote them, read with
````

Before: `const auto line = text.find("\nf 1 0 0 0 ");`

## Line 424

````cpp
// today's temperament.
````

Before: `const auto line = text.find("\nf 1 0 0 0 ");`

## Line 459

````cpp
// The founder's nine genes: its temperament's three are written at their defaults, so its
````

Before: `const auto line = text.find("\nf 1 0 0 0 ");`

## Line 460

````cpp
// factors keep their places; seven genes, as step 3 wrote them, read with factors of 1.
````

Before: `const auto line = text.find("\nf 1 0 0 0 ");`

## Line 470

````cpp
// 10, above the range's 8
````

Before: `check_refused(wrong, "holds a gene of a body, a temperament or a mutation out of its range");`

## Line 490

````cpp
// A world that ran on has another fingerprint than the stored one.
````

Before: `std::istringstream stored_text(snapshot.str());`

## Line 511

````cpp
// World::store() without the header line is no snapshot.
````

Before: `CHECK_THROWS_AS(refused(stored(world)), std::runtime_error);`
