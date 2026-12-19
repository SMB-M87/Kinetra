# Comments of labs/evo/tests/clusters_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/clusters_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
// The groups of creatures and the jump between them (#631), on the release's open world.
````

Before: `namespace {`

## Line 21

````cpp
/// Which group each creature of `world` is in, by its place in World::creatures(): the group
````

Before: `std::vector<std::size_t> group_of(const evo::World &world,`

## Line 22

````cpp
/// whose box holds it and whose count it adds to, found again by brute force over the reach.
````

Before: `std::vector<std::size_t> group_of(const evo::World &world,`

## Line 27

````cpp
// A flood over every pair within the reach, labelled by its first creature.
````

Before: `std::vector<std::size_t> flood(creatures.size(), creatures.size());`

## Line 45

````cpp
// The flood's groups by size, as the clusters come: largest first, ties by first creature.
````

Before: `std::vector<std::size_t> sizes(creatures.size(), 0);`

## Line 71

````cpp
// namespace
````

Before: `TEST_CASE("the groups of the release world are its creatures within two sense reaches, by tribe") {`

## Line 111

````cpp
// The release world's population lives in more than one group: the open world spreads it.
````

Before: `CHECK(clusters.size() > 1);`

## Line 123

````cpp
// Half a second on: the creatures moved, the groups are still those of the start.
````

Before: `application.advance(0.5, {}, camera);`

## Line 128

````cpp
// Past the second: found again.
````

Before: `application.advance(0.6, {}, camera);`

## Line 154

````cpp
// The map's point, in the same frame as a jump.
````

Before: `evo::Commands look;`

## Line 160

````cpp
// The jump after it goes on where the walk stood.
````

Before: `application.advance(0, jump, camera);`

## Line 166

````cpp
// The application against a twin world that runs the same ticks and is explored by the same
````

Before: `evo::Application application(evo::stored_open_world());`

## Line 167

````cpp
// view in the same order, without an application and so without groups.
````

Before: `evo::Application application(evo::stored_open_world());`

## Line 185

````cpp
// Over three simulated seconds the groups were found again at least twice.
````

Before: `CHECK(found >= 2);`
