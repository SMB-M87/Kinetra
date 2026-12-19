# Comments of labs/evo/tests/test_worlds.h

Raw material, not published: the comments removed from `labs/evo/tests/test_worlds.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// Brains and small worlds that the tests of the world and of settling share.
````

Before: `namespace evo::testing {`

## Line 17

````cpp
/// A brain that steers toward its attractor and stands without one: a hidden unit for each
````

Before: `inline Brain chaser() {`

## Line 18

````cpp
/// direction of the attractor, passed on to the action of the same direction.
````

Before: `inline Brain chaser() {`

## Line 29

````cpp
/// A brain whose actions are `forward` and `left` exactly, whatever it senses: a bias so large
````

Before: `inline Brain steady(float forward, float left) {`

## Line 30

````cpp
/// that the squash of 1 rounds to 1 in floats, times the share asked.
````

Before: `inline Brain steady(float forward, float left) {`

## Line 35

````cpp
// squash(b) = b / (1 + |b|): a share s of 1 needs b = s / (1 - |s|), and 1 a huge one.
````

Before: `const auto bias = [&](float share) {`

## Line 44

````cpp
/// A small meadow without rocks, food or rescue, with exact copies of its founders.
````

Before: `inline WorldSettings bare(int grazers, int hunters) {`

## Line 63

````cpp
/// `world` as World::store() writes it.
````

Before: `inline std::string stored(const World &world) {`

## Line 70

````cpp
/// A hash of what a tick changes most: the creatures' places, motion, energy, grains and
````

Before: `inline std::uint64_t pulse(const World &world) {`

## Line 71

````cpp
/// actions, the food, and under flow every count of the ledger; cheap enough for every tick.
````

Before: `inline std::uint64_t pulse(const World &world) {`

## Line 96

````cpp
/// Restores `world` from its stored text under `rules`, runs both for `seconds` and requires
````

Before: `template <class Require>`

## Line 97

````cpp
/// that they stay alike: the pulse every tick, the stored text every second.
````

Before: `template <class Require>`

## Line 115

````cpp
// namespace evo::testing
````
