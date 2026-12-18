# Comments of labs/demo/tests/scenario_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/scenario_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
// namespace
````

Before: `TEST_CASE("the catalog lists twelve scenarios in launcher order with their CLI names") {`

## Line 38

````cpp
// Walls and agents of each authored scene before its layout became data (#502, step 3).
````

Before: `const std::vector<std::pair<demo::Scenario, std::pair<std::size_t, std::size_t>>> scenes{`

## Line 55

````cpp
// The frame's four walls come first, then the layout's, then GRAVITY's two platforms.
````

Before: `const auto walls = scene.streamer().handles();`

## Line 73

````cpp
// The player, GRAVITY's six props, then one agent per home, on the body built there.
````

Before: `CHECK(scene.bodies().moving_count() == 1 + (layout.props ? 6 : 0) + layout.homes.size());`

## Line 88

````cpp
// A plan for another number of agents than the scene's is refused.
````

Before: `const auto rally = demo::builtin_layout(demo::Scenario::rally);`

## Line 157

````cpp
// The route winds through the labyrinth: about 75 units, 23 seconds alone, and the
````

Before: `for (int frame = 0; frame < 120 * 45 && scene.walker().goal(); ++frame)`

## Line 158

````cpp
// shuttling agents in its corridors slow the player down.
````

Before: `for (int frame = 0; frame < 120 * 45 && scene.walker().goal(); ++frame)`

## Line 188

````cpp
// After both groups arrived and paused, they turn and every agent comes home.
````

Before: `const auto home = [&] {`
