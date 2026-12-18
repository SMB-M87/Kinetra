# Comments of tests/avoidance_guarantee_property_tests.cpp

Raw material, not published: the comments removed from `tests/avoidance_guarantee_property_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The property suite of AvoidanceGuarantee::hard in kinetra::avoid_collisions
````

Before: `#include "guarantee_crowd.h"`

## Line 2

````cpp
// (include/kinetra/simulation/avoidance.h), with kinetra::SweptNeighbors (broad_phase.h) choosing
````

Before: `#include "guarantee_crowd.h"`

## Line 3

````cpp
// the neighbors: no pair of cooperating agents, nor an agent and a wall, comes within the
````

Before: `#include "guarantee_crowd.h"`

## Line 4

````cpp
// clearance in 10^6 randomized updates of crowds of circles, boxes, turned boxes and polygons, at
````

Before: `#include "guarantee_crowd.h"`

## Line 5

````cpp
// four step sizes and four power-of-two scales, while the crowds keep moving; once with each
````

Before: `#include "guarantee_crowd.h"`

## Line 6

````cpp
// StepDisplacement, the second moving the agents as World::step() does
````

Before: `#include "guarantee_crowd.h"`

## Line 7

````cpp
// (kinetra::world_step_position in physics.h). Labelled `slow`: about 2 s per case in
````

Before: `#include "guarantee_crowd.h"`

## Line 8

````cpp
// Release, 20 s in Debug.
````

Before: `#include "guarantee_crowd.h"`

## Line 26

````cpp
/// What a run of the property suite found.
````

Before: `struct RunReport {`

## Line 29

````cpp
/// The distance the agents travelled over the distance they would at full speed throughout.
````

Before: `double travel_share{};`

## Line 34

````cpp
/// Runs `steps` updates of a random crowd of `count` agents at step `dt` and `scale`. Each agent
````

Before: `RunReport run_crowd(std::uint32_t seed, std::size_t count, int steps, float dt, float scale,`

## Line 35

````cpp
/// seeks its goal, gets a new one on arrival, and gets as neighbors every body SweptNeighbors
````

Before: `RunReport run_crowd(std::uint32_t seed, std::size_t count, int steps, float dt, float scale,`

## Line 36

````cpp
/// pairs it with and every body within its ORCA range; positions move as `displacement` says,
````

Before: `RunReport run_crowd(std::uint32_t seed, std::size_t count, int steps, float dt, float scale,`

## Line 37

````cpp
/// by the result's velocity or as World::step() moves a body under the result's acceleration.
````

Before: `RunReport run_crowd(std::uint32_t seed, std::size_t count, int steps, float dt, float scale,`

## Line 96

````cpp
/// Runs the crowds of one step size at the four scales: a quarter of the 10^6 updates, 62,500
````

Before: `void check_step_size(float dt, std::uint32_t seed,`

## Line 97

````cpp
/// agent updates per scale (20 agents for 3,125 steps). One case per step size and displacement,
````

Before: `void check_step_size(float dt, std::uint32_t seed,`

## Line 98

````cpp
/// so that CTest runs them in parallel.
````

Before: `void check_step_size(float dt, std::uint32_t seed,`

## Line 112

````cpp
// The crowd moves rather than standing still to stay apart.
````

Before: `CHECK(report.travel_share > 0.1);`

## Line 118

````cpp
// namespace
````

Before: `TEST_CASE("No pair comes within the clearance at a step of 1/20: 250,000 updates at four scales") {`
