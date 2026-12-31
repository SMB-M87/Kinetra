# Planning a route on a weighted grid

Some worlds are grids to begin with: a maze, a factory floor. There a cell is free or a wall, and some free cells are worse than others, because they are crowded or dangerous. A weighted grid finds the cheapest way through such a world. It can also look for a place without knowing where it is, such as the nearest spot to hide.

## Table of contents

- [Cells with a price](#cells-with-a-price)
- [Routes of equal cost](#routes-of-equal-cost)
- [Straight lines while searching](#straight-lines-while-searching)
- [Looking for a place, not a goal](#looking-for-a-place-not-a-goal)
- [Following a grid route](#following-a-grid-route)
- [Boxes that stand on the grid](#boxes-that-stand-on-the-grid)
- [Walls and routes in step](#walls-and-routes-in-step)
- [The cells under a line](#the-cells-under-a-line)
- [Limits](#limits)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## Cells with a price

`WeightedGrid` divides the world into rectangular cells, starting at (0, 0). Every cell starts free, with weight zero. `block()` makes a cell a wall, `weights()` replaces all weights at once.

A step costs its length times one plus the weight of the cell it enters. Take cells of size 1: a step into an ordinary cell costs 1, and into a cell of weight 2 it costs 3. The planner walks around it as long as the detour costs less than 3. Weights cannot be negative, so no step is ever cheaper than its length, and the search (A*) can use the straight distance as its estimate.

Steps go in eight directions. A diagonal one is allowed only when both cells beside it are free, so a route never cuts the corner of a wall.

`path(start, goal, half_extents)` gives the route. `half_extents` is half the size of the mover, a box that does not turn; leave it out and the mover is a point. The box may touch a wall. Start and goal keep their exact position. An unreachable or blocked end gives an empty route. To rule out unreachable goals without a search, ask [which parts of the grid are connected](Engine-navigation-grids-areas).

The grid differs from [`Navigation`](Engine-navigation-planning) in what it knows. `Navigation` takes a photograph of round and turned bodies anywhere. The weighted grid knows only cells, but cells with a price, and you change them one by one.

## Routes of equal cost

On an open floor many routes cost the same, and the planner has to pick one. By default the numbering of the cells decides. That is repeatable, but it depends on how the floor lies: turn the whole floor by a quarter, and two movers that meet head-on may pass each other on the other side.

Give `path()` the last argument `RouteTies::travel` when a turned floor must give the turned route. The direction of travel then decides: of two equal routes it takes the one further to the right of the line from start to goal, so two movers that meet, each with such a choice, both keep right. Right is toward +y for a mover that travels toward +x, which is your right hand when y points down.

The option also changes what happens on the edge between two cells. By default such a point belongs to the cell toward +x or +y, so a point on the far border lies outside the grid. By travel it belongs to every open cell it touches: the route may start or end in any of them, and the far border counts as inside.

*The rule:* use the same `RouteTies` for a whole route. `clear()` takes it as its last argument, and `route_target` reads it from `GridRouteOptions::ties`. With the default there, a mover may not see a goal on such an edge that its route does reach. `any_angle_path()` and `search()` do not have the option. A route [planned in space and time](Engine-simulation-reservations#finding-the-earliest-arrival) does, for ways that arrive at the same moment.

## Straight lines while searching

`any_angle_path()` lets the search skip points it can see past, as [Theta*](Engine-navigation-planning#routes-at-any-angle) does. A straight line pays for each cell it crosses, by the length of line inside it. So a line does not get through a crowded area for free.

Two options in `AnyAngleOptions` hold lines back:

- `clearance` keeps a line at a distance from walls and from the edge of the grid. It counts only for these lines; ordinary steps to a neighbor cell are as in `path()`.
- `forbidden(cell, from, to)` lets the game veto a line over a cell. i4sim uses such a rule for its lanes, which keep a line off a place where it does not end. The grid offers the cells, the game decides.

Without weights the result is never longer than the route from `path()`, apart from rounding. If no line is in sight, it is the same route.

## Looking for a place, not a goal

An enemy that must reload does not know where to go. It knows what it wants: a cell from which you cannot see it. `search(start, accept, enter)` walks outward from the start, cheapest cells first, and offers each cell once to `accept`. The first one that is accepted ends the search, and you get the route to it. `enter` limits which cells the route may cross.

The order is fixed, so `accept` may count. Dotio uses that to skip a few hiding places before it takes one ([how an enemy hides](https://github.com/SMB-M87/Kinetra-Lab/wiki/Dotio-enemies#finding-a-place-to-hide)). The cell of the start is offered first. A search that finds nothing visits everything it can reach, which is expensive; remember that it failed until something changes.

## Following a grid route

A route over cells has a point in each cell. `route_target(position, route, grid, options)` removes the points that can be seen past, and returns the point to steer toward. `GridRouteOptions` holds the size of the box, the [rule for ties](#routes-of-equal-cost) with which the route was planned, and a `lookahead`: how far past a coming corner the mover may aim. With zero it still skips the points in sight.

Beware: this looks at walls only. It ignores weights and the rules you gave to `search` or `forbidden`, so a shortcut may cross a crowded or a forbidden cell. Where such rules must hold, follow the points as they are.

A straight run of points is checked with one test instead of one per point. Whether points lie on one line is decided without a tolerance, because a tolerance could include a point on the other side of an obstacle.

## Boxes that stand on the grid

The grid knows walls, but not the other movers that stand on the floor. `route_around_boxes()` takes a route and leads it around such boxes. If the route is already clear you get the same one back. The page on [simulation](Engine-simulation-box-routes) tells how it finds the corners to pass.

## Walls and routes in step

A game with a maze has two views of the same walls: one for collisions, one for routes. If they differ by one cell, a mover plans through a wall. `OccupancyRaster` holds both. `set_cell(row, column, value)` writes the cell, and blocks it in the planner when the value is not zero. `view()` gives the walls to the collision functions, `navigation()` gives the planner. Dotio keeps its maze in one.

`revision()` counts the writes. The same count means the same walls, so a game can keep a costly answer, such as a failed search, until the count changes.

`borders()` of the grid gives the outline of the free cells, with edges that lie on one line joined together. Without that, a body sliding along a smooth wall would meet a small seam at every cell.

## The cells under a line

In a level editor you draw a wall by dragging the pointer. The game sees the pointer only now and then, so it must fill in the cells between two positions. Testing points along the line can miss a cell when the line only cuts its corner. `crossed_cells(start, end)` gives every cell the line enters, each once, in order from start to end. With cells of 10 by 10 and row 0 at the top:

```text
(5, 5) to (45, 25)     (5, 5) to (25, 25)

# # . . .              # . . . .
. # # # .              . # . . .
. . . # #              . . # . .
```

The right line goes exactly through the corners. There it takes one diagonal step and leaves out the two cells beside the corner, which it only touches. Such a wall still stops a route, because a route [never cuts the corner of a wall](#cells-with-a-price).

- **On the edge between two cells** a line belongs to the cells toward +x or +y, as a point does for `cell(position)`. So a line along the far border crosses nothing.
- **The cells that hold the two ends** are in the list, even if the line only touches them.
- **Outside the grid** there are no cells: that part is left out, and the list may be empty.

Drawn backwards, a line gives the same cells in reverse order. Walls and weights play no part; whether a mover can go straight is a question for `clear()`.

## Limits

- At most 100,000 cells along one side and a million in all; the world must hold at least one whole cell. A last row or column that does not fit whole is left out.
- `OccupancyRaster` refuses a size where that would lose a cell. That happens sooner than you would think: 15 cells of 0.3 make 4.5, but in single precision only 14.99 cells fit in 4.5. For a `WeightedGrid`, [`grid_length`](Engine-math-physics-broad-phase#occupancy-grids) gives a length that does hold them all.
- `cell(position)` gives −1 outside the grid, and `blocked()` calls such a cell blocked. `center`, `block` and `weight` throw for it.
- `crossed_cells` throws for an end that is not finite, where `cell(position)` gives −1. Its first and last cell agree with `cell(position)`. In between, with a cell size that a float cannot hold exactly, such as 0.1, an edge may lie one rounding away from where `cell(position)` puts it.
- With `RouteTies::travel`, costs that differ by no more than rounding count as equal. That margin grows with the longest side of the grid, so on a very long grid with small weights a route can cost slightly more than the cheapest one.
- `accept`, `enter` and `forbidden` may be called any number of times, and must not change the grid.

The code is in [weighted_grid.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/weighted_grid.h) and [occupancy_raster.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/occupancy_raster.h). [Decision 0011](https://github.com/SMB-M87/Kinetra/wiki/2026-11-15-decision-0011-weighted-navigation-and-priority-steering) tells why this grid exists beside `Navigation`.
