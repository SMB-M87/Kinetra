# Comments of labs/evo/tests/body_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/body_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
// What a body's size and elongation do (#650, step 2): a scenario per claim of BodyScale.
````

Before: `namespace {`

## Line 22

````cpp
/// A brain whose actions are `forward` and `left`, whatever it senses: the biases of its two
````

Before: `evo::Brain steady(float forward, float left) {`

## Line 23

````cpp
/// steering outputs, after the hidden units' weights.
````

Before: `evo::Brain steady(float forward, float left) {`

## Line 32

````cpp
/// A wide meadow with one creature of `body`, deciding by `brain`, that neither eats nor
````

Before: `evo::World alone(const evo::Body &body, const evo::Brain &brain, evo::WorldSettings settings = bare(1, 0)) {`

## Line 33

````cpp
/// breeds.
````

Before: `evo::World alone(const evo::Body &body, const evo::Brain &brain, evo::WorldSettings settings = bare(1, 0)) {`

## Line 41

````cpp
/// The energy a still creature of `body` burns in `seconds`.
````

Before: `float burned(const evo::Body &body, float seconds) {`

## Line 49

````cpp
/// The speed of a creature of `body` after `ticks` of pushing as `brain` does from rest.
````

Before: `float speed_after(const evo::Body &body, const evo::Brain &brain, int ticks) {`

## Line 56

````cpp
/// The seconds a creature of `body` lives, with `settings` as given.
````

Before: `float life(const evo::Body &body, evo::WorldSettings settings) {`

## Line 68

````cpp
// namespace
````

Before: `TEST_CASE("a body of size 1 and elongation 1 scales nothing (#650)") {`

## Line 72

````cpp
// Exactly 1, so every recorded fingerprint holds.
````

Before: `for (const float factor :`

## Line 83

````cpp
// Mass 4 burns 4^(3/4), about 2.83 times as much; mass 1/4 about 0.35 times.
````

Before: `CHECK(big / plain == doctest::Approx(2.8284f).epsilon(0.001));`

## Line 86

````cpp
// It is born with, and stores, energy in proportion to its mass.
````

Before: `CHECK(alone(large, steady(0, 0)).creatures()[0].energy == 4 * evo::WorldSettings{}.birth_energy);`

## Line 92

````cpp
// Pushed forward for two seconds, each is at its own top speed.
````

Before: `const float top = evo::WorldSettings{}.max_speed;`

## Line 99

````cpp
// And it gets there sooner: after a tenth of a second its push has carried it farther.
````

Before: `CHECK(speed_after(large, ahead, 6) < speed_after({}, ahead, 6));`

## Line 105

````cpp
// A push sideways, the turn a moving body would make: in a tick from rest, before its
````

Before: `const auto aside = steady(0, 4);`

## Line 106

````cpp
// facing follows its velocity, it gains the fourth root of its elongation less speed.
````

Before: `const auto aside = steady(0, 4);`

## Line 110

````cpp
// Pushed forward the same way, it gains more.
````

Before: `const auto ahead = steady(4, 0);`

## Line 114

````cpp
// And over a tenth of a second sideways it is still behind.
````

Before: `CHECK(speed_after(elongated, aside, 6) < speed_after({}, aside, 6));`

## Line 119

````cpp
// Of age alone, its lifespan times mass^(1/4).
````

Before: `auto aging = bare(1, 0);`

## Line 126

````cpp
// Of hunger alone: it stores mass times as much and burns mass^(3/4) as fast.
````

Before: `auto starving = bare(1, 0);`

## Line 134

````cpp
// Chasers of three sizes in turn, pressed toward food that falls on one point.
````

Before: `auto settings = bare(30, 0);`

## Line 166

````cpp
// A tenth of a plain body's width, as for bodies of one size.
````

Before: `CHECK(most <= 0.1f);`
