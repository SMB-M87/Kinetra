# Moving crowds, formations and flocks

One mover with one route is simple. A hundred that all go to the same gate are not: a hundred searches for nearly the same route is a waste. This page shows three ways to move many at once: a field that everybody can read, places in a formation, and the rules by which birds fly together.

## Table of contents

- [One field for everybody](#one-field-for-everybody)
- [Better than counting cells](#better-than-counting-cells)
- [Seeing further than one step](#seeing-further-than-one-step)
- [Several goals](#several-goals)
- [Holding a place in a formation](#holding-a-place-in-a-formation)
- [Flocking](#flocking)
- [Staying inside a box](#staying-inside-a-box)
- [What to watch for](#what-to-watch-for)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## One field for everybody

Imagine the floor of a hall as a landscape, with the exit as its lowest point. Pour out water anywhere and it finds the exit, always downhill. A *flow field* is that landscape. It is computed once, and then every mover asks only: which way is down here?

`DistanceField` makes it from a [weighted grid](Engine-navigation-grids) and a goal. For each cell it knows the time to the goal; cells with a weight take longer. `direction(position)` returns the direction downhill, `time(cell)` the time that is left.

```mermaid
flowchart LR
    Grid["Weighted grid"] --> March["Spread out from the goal,<br/>nearest cells first"]
    Goal["Goal, or several goals"] --> March
    March --> Time["Travel time per cell"]
    Time --> Direction["Direction for<br/>any position"]
    Direction --> Many["Every mover<br/>reads the same field"]
```

*Takeaway:* the work is done once per goal, not once per mover.

Which one should you use?

- **A route per mover** when everybody goes somewhere else.
- **A field** when many share a goal, or a group of goals.

The field copies what it needs from the grid. If the grid changes, make a new field. Demo keeps its fields per goal, and decides how long each stays valid.

## Better than counting cells

A normal search over a grid goes in eight directions, so its distances are a little off. The field spreads like a wave instead (*fast marching*), and bends smoothly around corners. In an open hall its directions point nearly straight at the goal, not in steps of 45 degrees.

The field takes the size of the mover into account, if you pass its half extents. A cell counts as reachable when the box fits there, and a chain of free steps leads from it to the goal.

Between the cell centers the direction is blended, so a mover does not jerk at each border. Near a wall that could go wrong, because the blend could point into the wall. So the field leaves out what lies behind one. A mover that takes steps smaller than a cell never gets into a blocked cell that way. At the goal itself, and in places from which there is no way, the direction is zero.

## Seeing further than one step

Whoever only knows which way is down right here follows every bend of the field, even when the corner ahead is already in sight. It is better to aim at the farthest point of the way down that you can see. For that a mover needs the way itself, not only its first direction.

`walk(position, length, step, route)` gives it: the points you pass when you go down the field from `position`, one every `step`, until `length` is covered or a goal is reached. Hand that list to [`route_target`](Engine-navigation-grids), which picks the point to steer toward. The list is yours and is cleared first, so one list can serve every mover in turn.

Every step of a walk leads down, so it cannot go in circles. `direction` alone can: beside cells of very different weights it may lead back and forth between two of them.

- **Step length**: at most half the shorter side of a cell; a longer step throws. Half is also the best choice, since a shorter step notices a goal later.
- **Coordinates**: the points count from the corner of the field. If your grid has an origin, add it to each point.
- **An empty list** means that there is no way down from here: outside the field, in a blocked or unreachable cell, or exactly on a goal. So it does not prove that the mover has arrived.
- **Wide movers**: with half extents, the box is known to fit at the centers of the cells only. Between them it can overlap a blocked cell, and a mover can end up in a cell from which every walk is empty. The game needs its own way back from there.
- **Two ways of equal length**: the farthest visible point can change sides at every tick, and the mover turns around each time. Let it remember its side, or aim at the first point of the walk.

## Several goals

Give the field a list of goals, such as all exits of a hall. Each mover then goes to the exit it can reach soonest, and the crowd divides itself. A goal inside a wall is skipped. It costs one field, not one per exit.

On the border between two exits the time may be slightly too low, by less than one cell.

## Holding a place in a formation

A swarm flies in a pattern, and the pattern itself moves and turns. Each member has a *slot*. Steer toward the slot and you are always late: by the time you get there it has moved.

`track_slot(position, slot, slot_velocity)` solves that by copying the velocity of the slot and adding only a correction for the distance. The correction is `gain` times the offset, 2 per second by default, and the total never exceeds `max_speed`, 1 by default. The offset then shrinks smoothly: with a gain of 2 about 14 % is left after one second. That works as long as the slot moves slower than the top speed.

The game decides where the slots are, how they move, and who gets which one. For the last question `min_cost_assignment` can find the [cheapest division](Engine-simulation-fleet#who-takes-which-job).

## Flocking

Birds in a flock have no leader and no plan. In 1987 Craig Reynolds showed that three simple rules are enough. `flock_forces()` computes them for one bird, among its `mates`:

- **Separation**: get away from those who are very close; the closer they are, the more they count.
- **Alignment**: fly in the average direction of the others.
- **Cohesion**: go to the middle of the group, and slow down as you get closer.

Each rule gives a wanted velocity, and the push is the difference with the present one. They are added with weights of 1.5, 1 and 1, and the sum is limited to `max_acceleration`. You get the separate parts too, to draw them or to weigh them yourself.

Choose a `radius` within which others count, and a smaller `separation_radius`; zero switches separation off. If nobody is near, nothing happens. You may leave the bird itself in the list: whoever is at exactly the same position is skipped.

Evo uses this as a teacher: its creatures learn from birds that follow these rules.

## Staying inside a box

A flock without borders flies away. `contain()` pushes a body back when it comes within `margin` of the edge of a box. It does not touch a body that is already flying inward fast enough. If the box is narrower than two margins, the lower edge wins.

## What to watch for

- Finding who is near is the game's work, for flocks as well as slots. A `PointIndex` or `SpatialGrid` does it quickly.
- The same input gives the same bits on each compiler. For flocks the order of the list counts: another order may change the last bit of a sum.
- Settings below zero, or positions that are not numbers, throw.

The code: [distance_field.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/distance_field.h), [slot_tracking.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/slot_tracking.h) and [flocking.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/flocking.h). The [design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-paths-smoothing#flow-fields-for-crowds) compares the ways to compute a field.
