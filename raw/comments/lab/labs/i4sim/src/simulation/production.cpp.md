# Comments of labs/i4sim/src/simulation/production.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/production.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
// Value-initialized: a default-initialized producer leaves its definition's model
````

Before: `Producer p{};`

## Line 17

````cpp
// uninitialized, and GCC 16 on Windows took the assignment below for a read of it.
````

Before: `Producer p{};`

## Line 91

````cpp
// The cheapest supporting producer, weighing its queue against the transport distance.
````

Before: `double best = std::numeric_limits<double>::infinity();`

## Line 110

````cpp
// Whether a producer can take the product depends on its blocked flag and its
````

Before: `if (auto *unavailable = unavailable_at(product); unavailable && !available)`

## Line 111

````cpp
// queue, which availability_ counts, and on the queue limit and the floor's blocked
````

Before: `if (auto *unavailable = unavailable_at(product); unavailable && !available)`

## Line 112

````cpp
// cells, which never change: until the count moves, a search for this kind and
````

Before: `if (auto *unavailable = unavailable_at(product); unavailable && !available)`

## Line 113

````cpp
// step would skip every producer again, and update_product() leaves it out. Only a
````

Before: `if (auto *unavailable = unavailable_at(product); unavailable && !available)`

## Line 114

````cpp
// search that skipped every producer is remembered: one that found a producer and
````

Before: `if (auto *unavailable = unavailable_at(product); unavailable && !available)`

## Line 115

````cpp
// chose none, as a nonfinite transport distance makes it, depends on the mover's
````

Before: `if (auto *unavailable = unavailable_at(product); unavailable && !available)`

## Line 116

````cpp
// position too.
````

Before: `if (auto *unavailable = unavailable_at(product); unavailable && !available)`

## Line 134

````cpp
// A rescheduled product whose mover waits away from a processing place, at its parking
````

Before: `const int cell = floor.grid().cell(m.body.position);`

## Line 135

````cpp
// place after a blocked producer for example, leaves the way a queued one does: approach()
````

Before: `const int cell = floor.grid().cell(m.body.position);`

## Line 136

````cpp
// sends it once the product heads the queue, through DEPARTURE CHECK. A mover that just
````

Before: `const int cell = floor.grid().cell(m.body.position);`

## Line 137

````cpp
// finished at a processing place leaves at once, or it would block that producer.
````

Before: `const int cell = floor.grid().cell(m.body.position);`

## Line 138

````cpp
// A position off the grid (the strip a blueprint whose dimension is no multiple of its
````

Before: `const int cell = floor.grid().cell(m.body.position);`

## Line 139

````cpp
// cells leaves) is no processing place.
````

Before: `const int cell = floor.grid().cell(m.body.position);`

## Line 144

````cpp
// Not yet at the head, it waits at a holding place for its new producer, as a queued
````

Before: `const auto &queue = producers_[*product.producer].queue;`

## Line 145

````cpp
// product does.
````

Before: `const auto &queue = producers_[*product.producer].queue;`

## Line 159

````cpp
// The nearest free automatic mover that can actually depart toward the goal, the first by
````

Before: `const auto &fleet = goals.fleet;`

## Line 160

````cpp
// index among equally near ones. Planning a departure is a grid search, so the movers are
````

Before: `const auto &fleet = goals.fleet;`

## Line 161

````cpp
// tried nearest first and the first with a route is taken: the mover a scan in index
````

Before: `const auto &fleet = goals.fleet;`

## Line 162

````cpp
// order chooses, with its route, without planning for the movers it would replace.
````

Before: `const auto &fleet = goals.fleet;`

## Line 163

````cpp
// A distance that is not below infinity, NaN included, never wins that scan.
````

Before: `const auto &fleet = goals.fleet;`

## Line 164

````cpp
// A mover at an enclosed parking place counts one mover length farther: an outer mover
````

Before: `const auto &fleet = goals.fleet;`

## Line 165

````cpp
// goes first, so the inner ones stay where their neighbors will not close them in, unless
````

Before: `const auto &fleet = goals.fleet;`

## Line 166

````cpp
// one stands clearly nearer.
````

Before: `const auto &fleet = goals.fleet;`

## Line 190

````cpp
// A product waits here every tick while every producer of its step is blocked or
````

Before: `const auto *unavailable = p.producer ? nullptr : unavailable_at(p);`

## Line 191

````cpp
// full. While nothing changed since a search for its kind and step found that,
````

Before: `const auto *unavailable = p.producer ? nullptr : unavailable_at(p);`

## Line 192

````cpp
// schedule() would pass its checks, skip every producer again and return.
````

Before: `const auto *unavailable = p.producer ? nullptr : unavailable_at(p);`

## Line 201

````cpp
// A held or yielding mover does not wait for its departure; its wait starts again
````

Before: `departure_waits_.erase(p.id);`

## Line 202

````cpp
// when it is back, so the limit never lets it leave unchecked at once.
````

Before: `departure_waits_.erase(p.id);`

## Line 236

````cpp
// Reserve a queue slot without allowing two movers to occupy the
````

Before: `if (distance(m.destination, goal) < goals.motion.same_point(m.destination, goal))`

## Line 237

````cpp
// same processor. Waiting agents stage outside processing cells.
````

Before: `if (distance(m.destination, goal) < goals.motion.same_point(m.destination, goal))`

## Line 255

````cpp
// A mover still on its way to its holding place turns toward the producer as before:
````

Before: `departure_waits_.erase(p.id);`

## Line 256

````cpp
// held back in the aisle it would drive on into its parking row and could seal itself in.
````

Before: `departure_waits_.erase(p.id);`

## Line 260

````cpp
// A queued mover waits at its holding place, often a parking row, where parked
````

Before: `auto route = plan_route(goals.floor, goals.fleet, goals.motion, goals.fleet.index(m), goal, true);`

## Line 261

````cpp
// neighbors can stand on the plain grid route. Like a newly allocated mover it leaves
````

Before: `auto route = plan_route(goals.floor, goals.fleet, goals.motion, goals.fleet.index(m), goal, true);`

## Line 262

````cpp
// along a route refined around stationary footprints: on the plain route it would steer
````

Before: `auto route = plan_route(goals.floor, goals.fleet, goals.motion, goals.fleet.index(m), goal, true);`

## Line 263

````cpp
// into the corner of a parked neighbor, and SAFETY STOP would hold it there.
````

Before: `auto route = plan_route(goals.floor, goals.fleet, goals.motion, goals.fleet.index(m), goal, true);`

## Line 266

````cpp
// Without the check it takes the plain route when no refined one exists. A wait that
````

Before: `departure_waits_.erase(p.id);`

## Line 267

````cpp
// the operator ended by turning the check off does not count later.
````

Before: `departure_waits_.erase(p.id);`

## Line 289

````cpp
// Consecutive operations at the same station retain the
````

Before: `producer.remaining = unsigned(goals.motion.processing);`

## Line 290

````cpp
// reservation instead of clearing and re-entering its approach.
````

Before: `producer.remaining = unsigned(goals.motion.processing);`

## Line 311

````cpp
// namespace i4sim::detail
````
