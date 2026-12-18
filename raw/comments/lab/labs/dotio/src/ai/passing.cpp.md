# Comments of labs/dotio/src/ai/passing.cpp

Raw material, not published: the comments removed from `labs/dotio/src/ai/passing.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// Passing geometry in legacy pixels, for enemies of radius 20: the gap kept between two
````

Before: `constexpr float passing_gap = 6, passing_exit_offset = 12, passing_formation_room = 24, passing_clearance = 2;`

## Line 16

````cpp
/// passing enemies and before a destination, how far past the midpoint the exits lie, the
````

Before: `constexpr float passing_gap = 6, passing_exit_offset = 12, passing_formation_room = 24, passing_clearance = 2;`

## Line 17

````cpp
/// extra room along the line a plan needs, and the clearance added to each footprint.
````

Before: `constexpr float passing_gap = 6, passing_exit_offset = 12, passing_formation_room = 24, passing_clearance = 2;`

## Line 19

````cpp
/// Distance from a lane target within which an enemy has reached it, in legacy pixels.
````

Before: `constexpr float passing_arrival = 15;`

## Line 21

````cpp
/// Share of the top speed below which an enemy at a lane target counts as standing there.
````

Before: `constexpr float passing_stop_fraction = 0.25f;`

## Line 23

````cpp
/// Share of the distance of one update at the top speed by which the participants of a plan
````

Before: `constexpr float passing_progress_fraction = 0.05f;`

## Line 24

````cpp
/// must come closer to their targets, together, to count as progressing.
````

Before: `constexpr float passing_progress_fraction = 0.05f;`

## Line 26

````cpp
/// Updates over which conflicts are predicted (one second at 60 Hz), and between two
````

Before: `constexpr int passing_horizon = 60, passing_sample_updates = 4;`

## Line 27

````cpp
/// predicted positions of another mover in the lane guard.
````

Before: `constexpr int passing_horizon = 60, passing_sample_updates = 4;`

## Line 29

````cpp
/// Updates the lane ahead of a waiting enemy stays clear before it moves on; the longest
````

Before: `constexpr std::uint64_t passing_resume = 20, passing_timeout = 240, passing_retry = 60;`

## Line 30

````cpp
/// wait and stretch without progress; and the pause before a pair whose plan failed may
````

Before: `constexpr std::uint64_t passing_resume = 20, passing_timeout = 240, passing_retry = 60;`

## Line 31

````cpp
/// plan again.
````

Before: `constexpr std::uint64_t passing_resume = 20, passing_timeout = 240, passing_retry = 60;`

## Line 34

````cpp
/// Whether `enemy` follows its route in its current state, so it can join a passing plan.
````

Before: `bool follows_route(const Enemy &enemy, WanderMode wander) {`

## Line 38

````cpp
// namespace
````

Before: `void EnemyPassing::set(bool on, Tracker<Enemy> &enemies, const Grid &grid) {`

## Line 53

````cpp
// The plans that ended decide who plans again; the log only gets a copy.
````

Before: `const auto events = coordinator_.clear();`

## Line 72

````cpp
// Enemies that cannot move pass nobody.
````

Before: `if (!(force > 0)) {`

## Line 77

````cpp
// A constant push settles at four times its size per update: the top speed.
````

Before: `const float speed = 4 * force;`

## Line 89

````cpp
// One mover per pool slot, so plans keep their indices while slots fill and empty, and
````

Before: `const std::size_t slots = enemies.get_size();`

## Line 90

````cpp
// the player after them as a mover that never joins a plan.
````

Before: `const std::size_t slots = enemies.get_size();`

## Line 92

````cpp
// A kill empties a slot after one passing step and a spawn can refill it before the next,
````

Before: `std::vector<kinetra::PassingEvent> events;`

## Line 93

````cpp
// so the coordinator never sees it empty: a new lifetime in a slot ends the slot's plan.
````

Before: `std::vector<kinetra::PassingEvent> events;`

## Line 108

````cpp
// The default body is valid.
````

Before: `continue;`

## Line 132

````cpp
// An enemy whose plan ended resumes its trip on a route from where it stands; without
````

Before: `for (const auto &event : events)`

## Line 133

````cpp
// one its trip ends.
````

Before: `for (const auto &event : events)`

## Line 144

````cpp
// namespace dotio
````
