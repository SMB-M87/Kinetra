# Comments of labs/dotio/src/simulation.cpp

Raw material, not published: the comments removed from `labs/dotio/src/simulation.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 24

````cpp
/// Second word of the seed sequence of RandomStreams::wander, so that stream differs from the
````

Before: `constexpr std::uint32_t wander_stream = 0x57414E44;`

## Line 25

````cpp
/// population stream that the same seed starts.
````

Before: `constexpr std::uint32_t wander_stream = 0x57414E44;`

## Line 26

````cpp
// "WAND"
````

Before: `constexpr std::uint32_t behavior_stream = 0x42485652;`

## Line 27

````cpp
/// Second words of the seed sequences of RandomStreams::behavior and RandomStreams::placement.
````

Before: `constexpr std::uint32_t behavior_stream = 0x42485652;`

## Line 28

````cpp
// "BHVR"
````

Before: `constexpr std::uint32_t placement_stream = 0x504C4345;`

## Line 29

````cpp
// "PLCE"
````

Before: `constexpr std::uint32_t search_stream = 0x53524348;`

## Line 30

````cpp
// "SRCH"
````

Before: `}`

## Line 32

````cpp
// namespace
````

Before: `void RandomStreams::seed(std::uint32_t seed) {`

## Line 47

````cpp
// Throws before anything else in the world changes.
````

Before: `passing_.stop(get_enemies(), grid_);`

## Line 70

````cpp
// Slots start dormant; player-centered streaming alone chooses spawn density.
````

Before: `enemies_[i].is_active = false;`

## Line 88

````cpp
// Every route is planned again after the shift, and the lanes would lie elsewhere; the
````

Before: `passing_.end(get_enemies(), grid_, false);`

## Line 89

````cpp
// pursuit goals and the search's window too.
````

Before: `passing_.end(get_enemies(), grid_, false);`

## Line 120

````cpp
// Trim residency at cell boundaries, independently of camera pan/zoom.
````

Before: `const auto first = kinetra::grid_cell(center - retained_half, Grid::cell_size, Grid::origin);`

## Line 127

````cpp
// Only the entering and leaving strips change occupancy; set_cell() keeps the route
````

Before: `const auto inside = [](int row, int column, const std::array<int, 4> &bounds) {`

## Line 128

````cpp
// planner in step, and routes planned on the old cells are dropped.
````

Before: `const auto inside = [](int row, int column, const std::array<int, 4> &bounds) {`

## Line 146

````cpp
// Distance memberships count nearby threats smoothly, independent of player resources.
````

Before: `const auto &settings = difficulty_settings();`

## Line 147

````cpp
// An admission limit prevents new spawns when the near-player spawn area is already busy.
````

Before: `const auto &settings = difficulty_settings();`

## Line 149

````cpp
// Survival expands placement, while admission and fuzzy pressure stay local. The dying ticks
````

Before: `if (!waiting_)`

## Line 150

````cpp
// of a round that is over do not count.
````

Before: `if (!waiting_)`

## Line 170

````cpp
// No catch-up burst after pauses, blocked attempts or crowded periods.
````

Before: `int attempts = 0;`

## Line 198

````cpp
// Keep the complete body outside 1.1x maximum normal view, at every zoom.
````

Before: `const auto excluded_half = normal_half * 1.1f;`

## Line 248

````cpp
// The ring holds the last trace_count_ samples, the newest at (trace_count_ - 1) % size.
````

Before: `const std::size_t kept = std::min(trace_count_, trace_.size());`

## Line 300

````cpp
// Restart through the same offscreen population controller; resetting the
````

Before: `for (auto &enemy : get_enemies()) {`

## Line 301

````cpp
// whole fixed pool must not materialize hundreds of enemies near the player.
````

Before: `for (auto &enemy : get_enemies()) {`

## Line 352

````cpp
// The passing step before this moves no enemy, so the bolts' sweep starts from the same
````

Before: `projectiles_.record_enemies(get_enemies());`

## Line 353

````cpp
// positions whether it ran or not.
````

Before: `projectiles_.record_enemies(get_enemies());`

## Line 368

````cpp
// Sweep the actual movement segment, resolving only the earliest wall/body hit.
````

Before: `Tracker<Enemy> &Simulation::get_enemies() {`

## Line 369

````cpp
// This prevents vertical shots tunneling and bolts damaging enemies behind walls.
````

Before: `Tracker<Enemy> &Simulation::get_enemies() {`

## Line 393

````cpp
// namespace dotio
````
