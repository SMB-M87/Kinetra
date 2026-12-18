# Comments of labs/demo/src/simulation.cpp

Raw material, not published: the comments removed from `labs/demo/src/simulation.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
// namespace
````

Before: `Simulation::Simulation(int count, std::uint32_t seed, Scenario scenario, float length_scale)`

## Line 31

````cpp
// No terrain yet: the first stream() loads it.
````

Before: `add_player_and_props();`

## Line 69

````cpp
// Each agent keeps its body's mover index, which names its new body.
````

Before: `std::vector<std::size_t> agent_movers;`

## Line 77

````cpp
// The layout is simulated near the corner of the chunk that holds the
````

Before: `const auto center = navigation_area.center();`

## Line 78

````cpp
// center of its navigation area (#381). A layout moved by whole chunks, whose world
````

Before: `const auto center = navigation_area.center();`

## Line 79

````cpp
// coordinates hold it exactly, gives back the unmoved layout's coordinates bit for bit:
````

Before: `const auto center = navigation_area.center();`

## Line 80

````cpp
// each difference is a float, so the subtraction does not round. A nonfinite area keeps
````

Before: `const auto center = navigation_area.center();`

## Line 81

````cpp
// the world's origin and fails in the streamer below.
````

Before: `const auto center = navigation_area.center();`

## Line 93

````cpp
// The streamer validates the area before it changes anything, so a rejected area leaves
````

Before: `streamer_.arrange(std::move(obstacles), navigation_area);`

## Line 94

````cpp
// the simulation as it was.
````

Before: `streamer_.arrange(std::move(obstacles), navigation_area);`

## Line 97

````cpp
// What the simulation kept stays where it was in the world. Both corners are multiples
````

Before: `translate_kept(origin() - corner);`

## Line 98

````cpp
// of the chunk, so their difference is exact.
````

Before: `translate_kept(origin() - corner);`

## Line 105

````cpp
// The obstacles follow the movers in the world.
````

Before: `streamer_.place(bodies_);`

## Line 110

````cpp
// What the last tick recorded and read belongs to the movers before the arrangement.
````

Before: `record_.forget();`

## Line 121

````cpp
// A floating origin: the player's chunk becomes the origin before the player is far
````

Before: `bool rebased = false;`

## Line 122

````cpp
// enough out for floats to round by more than the simulation's slops.
````

Before: `bool rebased = false;`

## Line 134

````cpp
// Lifecycle distances are player-centered and independent of Ghost and current zoom.
````

Before: `const auto center = bodies_.body(bodies_.player()).position;`

## Line 145

````cpp
// What the last tick recorded and read belongs to the movers before streaming.
````

Before: `record_.forget();`

## Line 160

````cpp
// The plans name movers by their mover index, which eviction changes.
````

Before: `passing_adapter().end(population_.agents());`

## Line 163

````cpp
// What the last tick recorded and read belongs to the movers before eviction.
````

Before: `record_.forget();`

## Line 172

````cpp
// A zero component keeps its axis bit for bit, as the parts below do.
````

Before: `if (offset.x != 0)`

## Line 184

````cpp
// What the last tick recorded and read lies in the frame before.
````

Before: `record_.forget();`

## Line 190

````cpp
// Both corners are multiples of the chunk, so their difference is exact; a point near the
````

Before: `const Vec2 offset = this->origin() - streamer_.terrain().area(origin).min;`

## Line 191

````cpp
// new origin moves without rounding.
````

Before: `const Vec2 offset = this->origin() - streamer_.terrain().area(origin).min;`

## Line 323

````cpp
// The replay steers again on a tick's context that holds the kept inputs, and hands them
````

Before: `const PlayerControl no_input;`

## Line 324

````cpp
// back; a frame whose choice did not change only compares the record's choices.
````

Before: `const PlayerControl no_input;`

## Line 333

````cpp
// namespace demo
````
