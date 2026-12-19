# Comments of tools/capture/include/capture/scenes/showcase.h

Raw material, not published: the comments removed from `tools/capture/include/capture/scenes/showcase.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The length of one cycle of an i4sim showcase scene, measured headless, so a showcase clip
````

Before: `#include <filesystem>`

## Line 3

````cpp
// ends where the scene starts over and its GIF loops without a jump.
````

Before: `#include <filesystem>`

## Line 7

````cpp
/// Steps of Stage::step_seconds that one cycle of the showcase scene `blueprint` lasts, from
````

Before: `int showcase_cycle_steps(const std::filesystem::path &blueprint);`

## Line 8

````cpp
/// the step after the one that starts it with Space.
````

Before: `int showcase_cycle_steps(const std::filesystem::path &blueprint);`

## Line 9

````cpp
///
````

Before: `int showcase_cycle_steps(const std::filesystem::path &blueprint);`

## Line 10

````cpp
/// Runs the scene in a FactoryController, the headless half of the i4sim session, with the
````

Before: `int showcase_cycle_steps(const std::filesystem::path &blueprint);`

## Line 11

````cpp
/// stage's seed, update rate and step length, so it counts the steps the captured session
````

Before: `int showcase_cycle_steps(const std::filesystem::path &blueprint);`

## Line 12

````cpp
/// takes. A cycle ends at the step in which a mover sets off again after every mover has
````

Before: `int showcase_cycle_steps(const std::filesystem::path &blueprint);`

## Line 13

````cpp
/// stood still: the second time for a shuttle (out, pause, back, pause), the first time for
````

Before: `int showcase_cycle_steps(const std::filesystem::path &blueprint);`

## Line 14

````cpp
/// a restarting scene (run, pause, restart). The returned step is the first of the next
````

Before: `int showcase_cycle_steps(const std::filesystem::path &blueprint);`

## Line 15

````cpp
/// cycle. Throws std::invalid_argument when `blueprint` has no repeating scenario,
````

Before: `int showcase_cycle_steps(const std::filesystem::path &blueprint);`

## Line 16

````cpp
/// std::runtime_error when it cannot be loaded or does not complete a cycle within
````

Before: `int showcase_cycle_steps(const std::filesystem::path &blueprint);`

## Line 17

````cpp
/// two minutes.
````

Before: `int showcase_cycle_steps(const std::filesystem::path &blueprint);`

## Line 19

````cpp
// namespace capture
````
