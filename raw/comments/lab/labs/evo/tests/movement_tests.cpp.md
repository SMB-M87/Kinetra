# Comments of labs/evo/tests/movement_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/movement_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
// Movement::body (#652, step 3): a body thrusts along its heading against drag and turns that
````

Before: `namespace {`

## Line 17

````cpp
// heading within a turn rate, as BodyScale sets them from its size and elongation.
````

Before: `namespace {`

## Line 34

````cpp
/// A wide meadow of bodies with one creature of `body`, deciding by `brain` every tick, that
````

Before: `evo::World alone(const evo::Body &body, const evo::Brain &brain, evo::WorldSettings settings = bodies()) {`

## Line 35

````cpp
/// neither eats nor breeds.
````

Before: `evo::World alone(const evo::Body &body, const evo::Brain &brain, evo::WorldSettings settings = bodies()) {`

## Line 42

````cpp
/// The largest push and the top speed of `body` under the default settings.
````

Before: `float push_of(const evo::Body &body) {`

## Line 49

````cpp
/// The turn rate of `body` at `speed`, as move_body() sets it.
````

Before: `float rate_of(const evo::Body &body, float speed) {`

## Line 55

````cpp
/// The radius of the circle a creature of `body` runs at full thrust and full turn, once it
````

Before: `float circle_radius(const evo::Body &body) {`

## Line 56

````cpp
/// has settled into it.
````

Before: `float circle_radius(const evo::Body &body) {`

## Line 70

````cpp
// namespace
````

Before: `TEST_CASE("BodyScale's limits of a body are 1 for the round body of size 1, and grow as they should (#652)") {`

## Line 76

````cpp
// A keel: sideways drag elongation times the forward one, which stays push over top speed.
````

Before: `const auto stretched = evo::scale_of(elongated);`

## Line 80

````cpp
// A larger and longer body has more to swing round, and a longer one turns slower at most.
````

Before: `CHECK(evo::scale_of(large).turn_time == 2.f);`

## Line 114

````cpp
// Drag 3 per second: after three seconds within e^-9 of the top speed.
````

Before: `CHECK(kinetra::length(creature.velocity) ==`

## Line 117

````cpp
// Straight ahead, along a heading that never turned.
````

Before: `CHECK(creature.facing.x == heading.x);`

## Line 121

````cpp
// A larger body reaches its own, lower top speed.
````

Before: `auto heavy = alone(large, steady(1, 0));`

## Line 146

````cpp
// The velocity itself turns by that acceleration across it.
````

Before: `const float dt = evo::WorldSettings{}.tick_seconds;`

## Line 179

````cpp
// Its turn is left times its rate at rest; it follows in its turn time. Half a turn takes
````

Before: `for (const auto &body : {evo::Body{}, elongated, large, long_large}) {`

## Line 180

````cpp
// pi / rate plus about a turn time.
````

Before: `for (const auto &body : {evo::Body{}, elongated, large, long_large}) {`

## Line 195

````cpp
// On the spot: no thrust, so it never moved.
````

Before: `CHECK(world.creatures()[0].velocity == kinetra::Vec2{});`

## Line 199

````cpp
// A half ask turns half as fast.
````

Before: `auto half = alone({}, steady(0, 0.5f));`

## Line 220

````cpp
// A world of bodies goes on as bodies under the rules of gliders.
````

Before: `auto glide_rules = world.settings();`

## Line 233

````cpp
// Not version 7: what a world of gliders was written in before.
````

Before: `CHECK_FALSE(text.starts_with("evo-world 7\n"));`

## Line 266

````cpp
// The facing of the first creature: after `c`, nine counts, what it carries, three flags,
````

Before: `const auto row = text.find("\nc ") + 1;`

## Line 267

````cpp
// its position and its velocity.
````

Before: `const auto row = text.find("\nc ") + 1;`
