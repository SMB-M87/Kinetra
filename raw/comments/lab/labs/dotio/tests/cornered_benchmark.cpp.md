# Comments of labs/dotio/tests/cornered_benchmark.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/cornered_benchmark.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Times a cornered enemy: one that recovers two cells from a standing or walking player in an
````

Before: `#include "dotio/application.h"`

## Line 2

````cpp
// arena without a shelter, so that every shelter search finds nothing. The statistics of seeded
````

Before: `#include "dotio/application.h"`

## Line 3

````cpp
// games, which kinetra_dotio_behavior_benchmark reported beside this table, are kinetra_bench's
````

Before: `#include "dotio/application.h"`

## Line 4

````cpp
// now, through Dotio's adapter (dotio/testing/bench_adapter.h). Usage:
````

Before: `#include "dotio/application.h"`

## Line 5

````cpp
//
````

Before: `#include "dotio/application.h"`

## Line 6

````cpp
//   kinetra_dotio_cornered_benchmark [--updates N]
````

Before: `#include "dotio/application.h"`

## Line 22

````cpp
// Legacy pixels per grid cell.
````

Before: `constexpr int ticks_per_second = static_cast<int>(dotio::Application::real_time_ups);`

## Line 23

````cpp
/// Updates per simulated second; Dotio's fixed update rate.
````

Before: `constexpr int ticks_per_second = static_cast<int>(dotio::Application::real_time_ups);`

## Line 32

````cpp
// --- Cornered enemy. -------------------------------------------------------------------
````

Before: `struct Timing {`

## Line 34

````cpp
/// Wall time of a cornered enemy's updates.
````

Before: `struct Timing {`

## Line 41

````cpp
/// Plays `updates` fixed updates of an enemy that recovers two cells from the player, in an
````

Before: `Timing cornered(dotio::Difficulty difficulty, int updates, bool walking) {`

## Line 42

````cpp
/// arena with a wall only along its border: every cell is in the player's sight, so each
````

Before: `Timing cornered(dotio::Difficulty difficulty, int updates, bool walking) {`

## Line 43

````cpp
/// shelter search finds nothing. The player stands, or walks three cells to and fro, which
````

Before: `Timing cornered(dotio::Difficulty difficulty, int updates, bool walking) {`

## Line 44

````cpp
/// changes its cell about once a second. Decisions every third update, as in the game.
````

Before: `Timing cornered(dotio::Difficulty difficulty, int updates, bool walking) {`

## Line 51

````cpp
// The middle cell's center: the integer halves pick the cell.
````

Before: `const int middle_column = columns / 2, middle_row = rows / 2;`

## Line 58

````cpp
// Out of arrows, in sight and with hits to spare: it stays in recovery and searches at
````

Before: `for (int i = 0; i < 10; ++i)`

## Line 59

````cpp
// every decision, because the player is within 2.5 cells.
````

Before: `for (int i = 0; i < 10; ++i)`

## Line 93

````cpp
/// The updates of `--updates N`, or a minute's by default.
````

Before: `int parse_updates(int argc, char **argv) {`

## Line 103

````cpp
// namespace
````

Before: `int main(int argc, char **argv) {`
