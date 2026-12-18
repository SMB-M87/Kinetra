# Comments of labs/evo/tests/brain_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/brain_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 23

````cpp
// namespace
````

Before: `TEST_CASE("a brain without weights decides to do nothing") {`

## Line 71

````cpp
// A wanted call, however far off, changes nothing.
````

Before: `const float error = brain.learn(senses, {0.2f, 0.1f, 1}, 0.1f);`

## Line 75

````cpp
// The call's weights, the last output's, are those it had.
````

Before: `const std::size_t call_start = evo::gene_count - (evo::hidden_count + 1);`

## Line 83

````cpp
// The lesson: push forward as far as the attractor lies ahead, left as far as it lies left.
````

Before: `evo::Lessons lessons;`

## Line 147

````cpp
// Facing up, the world's +X lies to the right and its -X to the left.
````

Before: `CHECK(evo::to_body({1, 0}, up) == Vec2{0, -1});`

## Line 174

````cpp
// Three units away with a reach of twelve radii of a half: halfway.
````

Before: `CHECK(senses[evo::senses::attractor_near] == doctest::Approx(0.5f));`

## Line 188

````cpp
// Ahead to the left, surfaces 3 units apart of a reach of 6; behind, touching; one beyond reach.
````

Before: `const std::vector<evo::Neighbor> neighbors{{{4, 0.5f}, 0.5f}, {{-0.9f, -0.1f}, 0.5f}, {{0, 30}, 0.5f}};`

## Line 195

````cpp
// The nearer of two neighbors in one sector decides.
````

Before: `const std::vector<evo::Neighbor> two{{{4, 0.5f}, 0.5f}, {{2, 0.5f}, 0.5f}};`

## Line 198

````cpp
// Without hunters, the hunter senses stay empty.
````

Before: `for (std::size_t sector = 0; sector < evo::senses::sectors; ++sector)`

## Line 205

````cpp
// A grazer ahead to the left and a hunter behind to the right, both 2 units away.
````

Before: `const std::vector<evo::Neighbor> neighbors{{{3, 0.5f}, 0.5f}, {{-3, -0.5f}, 0.5f, true}};`

## Line 217

````cpp
// Sight reaches 6 units beyond the surfaces, hearing 12. A quiet caller ahead at a gap of
````

Before: `const std::vector<evo::Neighbor> neighbors{`

## Line 218

````cpp
// 2, a loud one to the left at a gap of 9, and a silent one close behind.
````

Before: `const std::vector<evo::Neighbor> neighbors{`

## Line 223

````cpp
// Loudness is the call times the nearness within hearing: 0.2 * (1 - 2/12) and 1 * (1 - 9/12).
````

Before: `CHECK(senses[evo::senses::heard_loud] == doctest::Approx(0.25f));`

## Line 228

````cpp
// Out of sight, the loud caller counts in no neighbor sector.
````

Before: `for (const std::size_t sector : {1u, 2u})`

## Line 231

````cpp
// Without the loud one, the quiet one ahead is heard; with no caller, nothing is.
````

Before: `const auto quiet = evo::sense(sensor, std::span(neighbors).first(1), {}, {}, &heard_from);`

## Line 245

````cpp
// A long wall to the right of a sensor that faces up, its face 2 units from the center.
````

Before: `const std::array<Vec2, 4> corners{Vec2{2, -50}, {3, -50}, {3, 50}, {2, 50}};`
