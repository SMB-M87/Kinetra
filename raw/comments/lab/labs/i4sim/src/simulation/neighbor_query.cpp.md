# Comments of labs/i4sim/src/simulation/neighbor_query.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/neighbor_query.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 25

````cpp
// The others stop counting on it to make room: Reciprocal's agents take the whole
````

Before: `body.motion = Motion::fixed;`

## Line 26

````cpp
// avoidance instead of half, and Improved's steering avoids it as a standing body.
````

Before: `body.motion = Motion::fixed;`

## Line 27

````cpp
// It still avoids them itself.
````

Before: `body.motion = Motion::fixed;`

## Line 32

````cpp
// The floor, and so its cell size, belongs to the simulation; the check keeps the index
````

Before: `const float cell = std::max(tick.goals.floor.cell_size().x, tick.goals.floor.cell_size().y);`

## Line 33

````cpp
// right should a step ever move to another floor.
````

Before: `const float cell = std::max(tick.goals.floor.cell_size().x, tick.goals.floor.cell_size().y);`

## Line 40

````cpp
// Under the guarantee, how far the movers' guarantee bounds reach, as each steering mover
````

Before: `tick.guarantee_reach = 0;`

## Line 41

````cpp
// meets the others: with its velocity, cooperating or not.
````

Before: `tick.guarantee_reach = 0;`

## Line 87

````cpp
// Under the guarantee the square also takes every mover whose guarantee bounds can meet this
````

Before: `const float reach = std::max(length(m.body.half_extents) + goals.floor.mover_max_extent() * 2 +`

## Line 88

````cpp
// one's: both reach at most `guarantee_reach` from their centers.
````

Before: `const float reach = std::max(length(m.body.half_extents) + goals.floor.mover_max_extent() * 2 +`

## Line 96

````cpp
// Validated once a tick, the neighbors need no validation in steering. From tick to
````

Before: `auto &valid = valid_[id];`

## Line 97

````cpp
// tick a body changes in its motion only, which is then all assign_valid() checks.
````

Before: `auto &valid = valid_[id];`

## Line 117

````cpp
// A border within `limit` of the mover has its bounding box within `limit` too, so the
````

Before: `const float limit = std::max(length(m.body.half_extents) + motion.speed * motion.horizon +`

## Line 118

````cpp
// index skips only borders the distance test would reject, and returns the others in
````

Before: `const float limit = std::max(length(m.body.half_extents) + motion.speed * motion.horizon +`

## Line 119

````cpp
// ascending order, as the loop over every border did.
````

Before: `const float limit = std::max(length(m.body.half_extents) + motion.speed * motion.horizon +`

## Line 120

````cpp
// Under the guarantee it also takes every border whose fixed box (MoverSteering's
````

Before: `const float limit = std::max(length(m.body.half_extents) + motion.speed * motion.horizon +`

## Line 121

````cpp
// border_agent(), within the border gap of the border) the mover's guarantee bounds can meet,
````

Before: `const float limit = std::max(length(m.body.half_extents) + motion.speed * motion.horizon +`

## Line 122

````cpp
// the box grown by half the clearance: the bounds reach at most `guarantee_reach` along each
````

Before: `const float limit = std::max(length(m.body.half_extents) + motion.speed * motion.horizon +`

## Line 123

````cpp
// axis, so less than 1.5 times that from its center.
````

Before: `const float limit = std::max(length(m.body.half_extents) + motion.speed * motion.horizon +`

## Line 145

````cpp
// namespace i4sim::detail
````
