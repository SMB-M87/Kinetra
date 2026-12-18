# Comments of labs/evo/tests/night_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/night_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 21

````cpp
/// The settings of one line, which has night and day (#1048), sheltered or not.
````

Before: `evo::WorldSettings night_settings(bool shelter = true) {`

## Line 28

````cpp
/// One line without the night, as it was before #1048.
````

Before: `evo::WorldSettings without_night() {`

## Line 48

````cpp
/// One line with a short day and night, of 4 s and 2 s, so a test sees several in a few seconds.
````

Before: `evo::WorldSettings short_nights() {`

## Line 61

````cpp
// namespace
````

Before: `TEST_CASE("night falls after the day's seconds and lasts the night's, again each day") {`

## Line 104

````cpp
// Seed 5's family is three at nightfall; unsheltered, a pack of three takes it before dawn.
````

Before: `auto unsheltered = night_settings(false);`

## Line 181

````cpp
// Every grazer draws: with a share of one the pack is the family, up to the limit.
````

Before: `auto all = night_settings();`

## Line 194

````cpp
// The same seed draws the same pack.
````

Before: `auto again = world_of(night_settings(), 4), other = world_of(night_settings(), 4);`

## Line 279

````cpp
// Tests from the tester session (#1048): the clock's rounding, a world stored by night, and the
````

Before: `TEST_CASE("the clock rounds the seconds left up and counts the second day and night as the second") {`

## Line 280

````cpp
// hand's hunters in a world with nights.
````

Before: `TEST_CASE("the clock rounds the seconds left up and counts the second day and night as the second") {`

## Line 330

````cpp
// Through dawn, a day, the next nightfall and its pack: the same world, tick for tick.
````

Before: `evo::testing::restore_and_compare(world, settings, 8, [](bool same) { REQUIRE(same); });`

## Line 336

````cpp
// Only a hunter of the night pays nothing (NightSettings); the hand's pack lives or dies by
````

Before: `const auto settings = night_settings();`

## Line 337

````cpp
// itself (World::release_hunters).
````

Before: `const auto settings = night_settings();`

## Line 341

````cpp
// In a corner, far from the family, so no catch feeds the pack in the second it is watched.
````

Before: `const auto corner = world.bounds().min + kinetra::Vec2{4, 4};`

## Line 383

````cpp
// The line `hand` names the pack, so the restored world tells it from the hand's hunters
````

Before: `evo::testing::restore_and_compare(world, settings, 2, [](bool same) { REQUIRE(same); });`

## Line 384

````cpp
// and goes on the same through dawn.
````

Before: `evo::testing::restore_and_compare(world, settings, 2, [](bool same) { REQUIRE(same); });`

## Line 395

````cpp
// Room for the family and the hand's hunters only, so no hunter of the night comes in.
````

Before: `auto settings = short_nights();`

## Line 408

````cpp
// Restored, the hand's hunters are no pack: they pay energy and stay at dawn alike.
````

Before: `evo::testing::restore_and_compare(world, settings, 2, [](bool same) { REQUIRE(same); });`
