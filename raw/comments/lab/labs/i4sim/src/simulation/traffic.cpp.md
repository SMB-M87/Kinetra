# Comments of labs/i4sim/src/simulation/traffic.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/traffic.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// Extra clearance in millimeters between a retreating mover and the corridor mouth.
````

Before: `constexpr float refuge_margin_mm = 4;`

## Line 16

````cpp
/// Extra length in millimeters of the exit pocket kept free at each corridor mouth.
````

Before: `constexpr float pocket_margin_mm = 6;`

## Line 18

````cpp
/// Retreat costs within this many millimeters count as equal.
````

Before: `constexpr float cost_tolerance_mm = 0.01f;`

## Line 20

````cpp
/// True when the body of `mover` overlaps `corridor` (already grown by the clearance).
````

Before: `bool inside(const Mover &mover, const Body &corridor) {`

## Line 24

````cpp
/// Depth in millimeters by which a mover must reach into an exit pocket to count as in it. A
````

Before: `constexpr float pocket_depth_mm = 0.01f;`

## Line 25

````cpp
/// mover that brakes before a pocket comes to rest flush against its stop line, the pocket's
````

Before: `constexpr float pocket_depth_mm = 0.01f;`

## Line 26

````cpp
/// edge, where the rounding of a position on the largest floor leaves it a thousandth of a
````

Before: `constexpr float pocket_depth_mm = 0.01f;`

## Line 27

````cpp
/// millimeter to either side: it waits outside and is no occupant.
````

Before: `constexpr float pocket_depth_mm = 0.01f;`

## Line 29

````cpp
/// Whether the box `body` reaches into `pocket` by more than `depth` (`pocket_depth_mm` in
````

Before: `bool in_pocket(Aabb body, Aabb pocket, float depth) {`

## Line 30

````cpp
/// world units) on both axes.
````

Before: `bool in_pocket(Aabb body, Aabb pocket, float depth) {`

## Line 34

````cpp
// namespace
````

Before: `Traffic::Traffic(const FloorPlan &floor)`

## Line 57

````cpp
// Coordination is an output of this tick; passing coordination sets its part too.
````

Before: `for (auto &m : fleet.movers)`

## Line 132

````cpp
// Both movers start a fresh progress measurement on their own routes.
````

Before: `for (auto id : {recovery.yielding, recovery.passing}) {`

## Line 155

````cpp
// Only two stalled movers that stand still and want to pass each other.
````

Before: `if (a.goal_source == GoalKind::making_way || b.goal_source == GoalKind::making_way || a.operator_held ||`

## Line 175

````cpp
// The refuge lies just behind the corridor mouth, one cell to either side.
````

Before: `for (float side : {-1.f, 1.f}) {`

## Line 196

````cpp
// The shorter retreat yields; on a tie the higher mover index does.
````

Before: `if (clear && (cost < best - cost_tolerance || (std::abs(cost - best) <= cost_tolerance &&`

## Line 220

````cpp
// The exit pockets reserved at the other corridors' mouths.
````

Before: `for (std::size_t k = 0; k < zones_.size(); ++k)`

## Line 225

````cpp
// The other movers, leg by leg: the index finds those near each leg. The partner is left
````

Before: `Vec2 from = m.body.position;`

## Line 226

````cpp
// out: the retreat backs away from it, and a standoff that ends flush keeps it within the
````

Before: `Vec2 from = m.body.position;`

## Line 227

````cpp
// clearance of the route's start, which would rule out every refuge (#244).
````

Before: `Vec2 from = m.body.position;`

## Line 242

````cpp
// At a position that is not finite no waypoint is within reach, and advance() would throw.
````

Before: `if (finite(yielding.body.position))`

## Line 268

````cpp
// Release stale reservations before considering any new grant. Existing grants
````

Before: `for (std::size_t j = 0; j < zones_.size(); ++j) {`

## Line 269

````cpp
// keep their exit even after a goal change, until request and occupancy clear.
````

Before: `for (std::size_t j = 0; j < zones_.size(); ++j) {`

## Line 301

````cpp
// A temporary parking trip can leave a zone enabled around it, but
````

Before: `if (m.goal_source == GoalKind::making_way || m.operator_held || !m.moving() ||`

## Line 302

````cpp
// cannot request entry or reserve the exit it is already avoiding.
````

Before: `if (m.goal_source == GoalKind::making_way || m.operator_held || !m.moving() ||`

## Line 309

````cpp
// A new goal may cancel a route while the mover is still coasting
````

Before: `const float braking_time = length(m.body.velocity) / motion.acceleration_limit + motion.reaction;`

## Line 310

````cpp
// toward the zone. Retain the request until braking can clear it.
````

Before: `const float braking_time = length(m.body.velocity) / motion.acceleration_limit + motion.reaction;`

## Line 326

````cpp
// Junctions have disjoint cells; route distance orders requests.
````

Before: `const float along =`

## Line 373

````cpp
// Ids are indices: 64-bit, while std::size_t has 32 bits on WebAssembly.
````

Before: `const auto slot = static_cast<std::size_t>(id);`

## Line 383

````cpp
// Leave a body-length exit pocket free at either mouth, even
````

Before: `const float braking =`

## Line 384

````cpp
// when a parked occupant has no route indicating its exit yet.
````

Before: `const float braking =`

## Line 409

````cpp
// No other mover may stand in the pocket or coast into it while braking.
````

Before: `for (auto other : index.query(exit.expanded(padding))) {`

## Line 430

````cpp
// Keep approaching traffic out of an admitted mover's exit pocket. Agents
````

Before: `for (std::size_t j = 0; j < zones_.size(); ++j) {`

## Line 431

````cpp
// already inside a pocket or junction may always leave; never trap an occupant.
````

Before: `for (std::size_t j = 0; j < zones_.size(); ++j) {`

## Line 474

````cpp
// Find where the whole body first clears the Minkowski-expanded zone,
````

Before: `const auto travel = to - from;`

## Line 475

````cpp
// then reserve enough space to brake outside, capped by the route goal.
````

Before: `const auto travel = to - from;`

## Line 500

````cpp
// namespace i4sim::detail
````
