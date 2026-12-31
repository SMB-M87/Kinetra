# Planning routes in space and time

Two vehicles must cross the same spot. A route on a map does not help them, because both routes are fine; they are only not fine *at the same moment*. This page describes how to plan a route that also knows when: the first vehicle books its path through space and time, and the next plans around the bookings, waiting a second where that is faster than going around.

## Table of contents

- [An example](#an-example)
- [The map: a roadmap](#the-map-a-roadmap)
- [The bookings: a reservation table](#the-bookings-a-reservation-table)
- [When is it safe?](#when-is-it-safe)
- [Finding the earliest arrival](#finding-the-earliest-arrival)
- [Planning a whole fleet](#planning-a-whole-fleet)
- [Keeping one table](#keeping-one-table)
- [Throws and edge cases](#throws-and-edge-cases)

[Simulation](Engine-simulation) · [Documentation index](Home)

## An example

Vehicle A drives east through a crossing and occupies it from second 4 to second 6. Vehicle B wants to go north through the same crossing and could be there at second 5. It has three choices: drive around, wait before the crossing until A has gone, or leave later. The planner compares them and picks the one that arrives first.

```mermaid
flowchart LR
    A["plan the first mover"] --> Book["reserve its trajectory"]
    Book --> Ask["next mover: when is each place free?"]
    Ask --> Plan["find the earliest arrival"]
    Plan --> Book
```

*Takeaway:* each mover plans against the reservations of those before it, and then adds its own.

## The map: a roadmap

A `Roadmap` ([roadmap.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/roadmap.h)) is a set of places and the straight moves between them. It does not check whether a move is possible. You add only moves your vehicle can make.

`grid_roadmap` makes one from a grid of walls. Every cell in which the vehicle fits becomes a place, joined to its eight neighbors wherever the straight move is clear. You can add your own places, such as parking spots and goals. A place that no clear move reaches stays in the map without neighbors, and you can recognize it by that.

On such a map the vehicle drives in eight directions. Give a **sight range** and all places within that range that see each other are joined too, so it can drive straight across an open floor. The range limits the work: without it, every place would look at every other.

## The bookings: a reservation table

A `ReservationTable` ([reservations.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/reservations.h)) keeps the pieces of path that others have booked. A piece, a `TrajectorySegment`, says: from here to there, starting at this time and ending at that, at constant speed. Standing still is a piece as well, and it may last forever, as for a parked vehicle.

With each booking comes the shape of the vehicle and a `margin` around it, for example its braking distance. The shape does not turn. Two bookings conflict when the shapes come closer than the table's `clearance` plus both margins at a time that both cover. Shapes that overlap or touch always conflict, also when clearance and margins are all 0: two vehicles on one spot are in each other's way. This is computed on the exact shapes, not on cells.

Times are seconds on your own clock, in double, so that a long run stays precise. The table never looks at a clock or a world itself.

## When is it safe?

Two questions feed the planner:

- `safe_intervals(shape, position)`: during which periods can I *stand* here? For the crossing above that is "until 4, and from 6".
- `blocked_departures(shape, from, to, duration)`: at which departure times would this *move* go wrong?

Both are rounded to the careful side by at most `time_tolerance`, one millisecond by default. A conflict shorter than that is not missed.

Why does each booking give only one blocked period per move? Everything moves in straight lines at constant speed. As you shift the departure, the smallest distance between the two first shrinks and then grows, once. So the bad departures form one period, and the function computes its two ends directly from the shapes. Rounded corners count as round: a place just outside the clearance is free. Behind a booking that never ends, such as a parked vehicle, the period never ends either.

## Finding the earliest arrival

Time has endlessly many moments, so a planner cannot try them all. The trick is to think in periods instead. For each place there are only a few safe periods, and within one period arriving earlier is never worse, because waiting is free. So the search needs to remember only one thing per place and period: the earliest arrival. This is *safe-interval path planning*, SIPP.

`plan_route(roadmap, table, request)` runs it. The request names the start, the goal, the start time, the speed and the shape. The answer holds all moves and waits up to the arrival, each starting where the one before ends. It is the earliest possible arrival on that roadmap, up to the time tolerance.

Often several routes arrive at that same earliest moment. By default the numbering of the places decides, so a turned map, or the same places added in another order, can give another route. Set the request's `ties` to `RouteTies::travel` and the direction of travel decides, [as on a grid](Engine-navigation-grids#routes-of-equal-cost): the way farther to the right of the line from start to goal wins. Arrivals count as equal when they differ by no more than the rounding of the positions, at most a quarter of `time_tolerance`, and the route may arrive that much later than the earliest.

*Beware:* only the arrival counts, not the distance. A vehicle that must wait for its goal anyway has time to spare, so by travel it may drive a detour on the right instead of standing still.

A goal counts only when the vehicle can stay there forever. Otherwise the plan would end with the vehicle parked in someone's way.

One margin does not always suit a whole route. Vehicles on the road need room to brake, while parked ones may stand almost against each other. With the wide margin, a vehicle in a tight parking place could never leave. Give the request `node_margins`, one margin per place of the roadmap, and they replace the margin of its shape. A move between two places takes the smaller of their margins over its whole length. On a map with a sight range one such move can be long, so a parking place then narrows the margin far out on the road.

## Planning a whole fleet

`plan_route` plans one vehicle. For a fleet, plan them one after another and book each result. For a vehicle that stays at its goal, add a standing piece that never ends. Who goes first and when to plan again are your decisions. The one who plans last pays the most, and an unlucky order can leave someone without a route.

Three things to remember:

- **`reserve` does not check.** It books what you give it, conflicts included. `conflicts()` lists each pair of bookings that collide and have different owners.
- **Leave out its own booking when you plan again.** A vehicle's old booking blocks it like any other. Release it first, or [ignore it in the question](#keeping-one-table).
- **Two vehicles that wait for each other** are not something this planner sees. [Dividing work and finding deadlocks](Engine-simulation-fleet) helps there.

The [planning design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-planning-assignment#reservations-in-space-and-time) compares this with other approaches.

## Keeping one table

Vehicle 7 gets a new goal while forty others drive on. Its new route must respect their bookings, but not its own old one, nor what has already passed. That needs no second table: one lasts the whole run, because `reserve` and `release` update only their own pieces in its index. Each question says what to leave out, with a `ReservationFilter`; for `plan_route` it is the request's `filter`. The default leaves out nothing.

- **`ignored_owners`** has one flag per owner number; a flag that is not 0 leaves that owner out. Owners past the end of the list are not left out. The filter only points at your flags, so they must outlive the call.
- **`ended_before`** leaves out bookings that ended before this time. One that ends exactly then still counts. Set it no later than the start of the route, or the plan can run through a booking that still counted.

Once vehicle 7 has booked its new route, others may have to give way. `conflicting_owners(7, filter)` names them, each once and in rising order. It finds the same collisions as `conflicts()`.

The flag of vehicle 7 itself does not matter here: `ignored_owners` leaves out only the *others*, so the flags that planned its route also serve this question. `ended_before` counts for both sides, so vehicle 7's own ended bookings are left out too.

The roadmap can stay too. Add the start and the goal as places, plan, and call `remove_last_node()` twice. Each call removes the place added last, with its moves.

## Throws and edge cases

- `plan_route` returns nothing when the start is not safe at the start time, when there is no route, also because a booking without end blocks every way, or after `max_expansions` steps (100,000 by default).
- It throws for a place that does not exist, for a speed that is not finite and positive, and for `node_margins` that are not one finite, nonnegative number per place.
- A shape may have at most 64 core points. Clearance and margins must not be negative, and only a standing piece may last forever.
- Points of a shape or a piece lie within 1e38 of zero on each axis (`max_planning_coordinate`), and finite times within 1e300 seconds (`max_planning_time`). Beyond that, `reserve` and `conflicts(shape, segment)` throw `std::invalid_argument`; the other questions refuse such a shape too. Far out, positions and times are accepted but lose precision.
- A move shorter than 1e-70 seconds counts as standing at its start.
- `reserve` checks everything first and changes nothing when something is wrong.
- `remove_last_node` throws `std::out_of_range` on an empty roadmap.
- Asking may happen from several threads at once. Booking and releasing may not.
