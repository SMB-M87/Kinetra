# Comments of labs/evo/tests/trials_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/trials_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// A grazer that walks to its food, and one that never moves.
````

Before: `const evo::Decoded walker{evo::testing::chaser(), evo::Role::grazer}, sitter{evo::Brain(), evo::Role::grazer};`

## Line 13

````cpp
// namespace
````

Before: `TEST_CASE("a duel starts with exact copies of its two creatures as tribes 0 and 1, without rescue") {`

## Line 38

````cpp
// Half of 24 grazers against half of 8 hunters is level.
````

Before: `CHECK(evo::DuelResult{{12, 4}, {24, 8}}.outcome() == evo::DuelOutcome::draw);`

## Line 47

````cpp
// A sitter starts with two units of energy and uses 0.06 a second: by two minutes its
````

Before: `constexpr double seconds = 120;`

## Line 48

````cpp
// line is gone, and with no rescue it stays gone.
````

Before: `constexpr double seconds = 120;`

## Line 59

````cpp
// The same duel again is the same duel.
````

Before: `CHECK(evo::fight(duel, 3, seconds).living == result.living);`

## Line 76

````cpp
// Thirty sitters eat only what grows under them.
````

Before: `CHECK(sat < offered / 10);`

## Line 79

````cpp
// Twice the time offers more, and a walker eats more of it.
````

Before: `CHECK(evo::forage(evo::testing::chaser(), habitat, 1, 120) > walked);`
