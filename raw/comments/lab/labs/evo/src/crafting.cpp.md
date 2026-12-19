# Comments of labs/evo/src/crafting.cpp

Raw material, not published: the comments removed from `labs/evo/src/crafting.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// A work site sits off the wall to leave room for steering around obstacles. Reach,
````

Before: `constexpr float work_setback = 3.f, work_reach = 2.5f, pickup_reach = 2.f;`

## Line 12

````cpp
/// the setback and the pickup distance are in body radii.
````

Before: `constexpr float work_setback = 3.f, work_reach = 2.5f, pickup_reach = 2.f;`

## Line 14

````cpp
/// Simulated seconds to pull a wedge free after a failed placement.
````

Before: `constexpr double retrieve_seconds = .5;`

## Line 20

````cpp
// namespace
````

Before: `WedgeSite WedgeMemory::choose(std::mt19937 &random) const {`

## Line 35

````cpp
// Useful placements are capped by the opening threshold, so their count fits in an int.
````

Before: `return std::min(rift_hits_to_open, rift_hits_ + static_cast<int>(tally_.useful_wedges) * wedge_damage);`

## Line 109

````cpp
// Replace the spent material where it can be gathered again.
````

Before: `add_stones(stones_per_wedge);`

## Line 112

````cpp
// A failed placement can teach this creature where to carry the same wedge next.
````

Before: `craft.destination = craft.memory.choose(tool_choice_);`

## Line 135

````cpp
// namespace evo
````
