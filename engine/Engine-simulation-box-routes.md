# Routing a box around boxes

A transport mover wants to go from one side of the floor to the other. The walls are on the map, so a route planner can go around them. But other movers stand on the floor too, and they are on no map. This page describes the step that bends an existing route around such boxes.

## Table of contents

- [From cells to corners](#from-cells-to-corners)
- [Bending a route](#bending-a-route)
- [Finding a place to stand](#finding-a-place-to-stand)
- [The search underneath](#the-search-underneath)
- [Throws and edge cases](#throws-and-edge-cases)

[Simulation](Engine-simulation) · [Documentation index](Home)

## From cells to corners

The planner on a grid ([weighted grids](Engine-navigation#weighted-grids-and-priority-steering)) knows only which cells are blocked. You could mark the cells under another mover as blocked too, but cells are coarse. A box that covers a sliver of a cell would block all of it, and a gap just wide enough would vanish.

So the second step thinks in corners. The shortest way past a box always goes by one of its corners:

```text
                 x---------------x      x  places the center of
                 |   +-------+   |         the moving box may turn
   start - - - - | - |  box  | - | - - - goal
                 |   +-------+   |
                 x---------------x
```

Each x lies so far from the obstacle that the moving box just fits: the half size of both boxes, plus a small margin. A detour via such a point is tight, where the center of a cell or a circle around the box would not fit at all.

## Bending a route

`route_around_boxes(grid, start, route, obstacles, options)` in [box_route.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/box_route.h) takes a route from the grid planner. If every leg of it is clear, the route comes back unchanged. If not, it collects the start, the points of the route and the corners of all obstacles close to it, and finds the shortest way through those points along lines that are clear.

"Clear" means two things. The box keeps out of the blocked cells of the grid, and, moving along the line, it stays `clearance` away from every obstacle. Touching a wall cell is allowed. The points of the old route stay in the set, because they lead around the walls.

The options are the half size of the moving box, the clearance, the margin at the corners, and `max_nodes`, 256 by default. i4sim keeps its own clearance and a margin of 3 mm.

The function keeps nothing between calls. Positions are in the grid's units, with the corner of the grid at (0, 0).

## Finding a place to stand

A goal in the middle of a cell is not always a place where the box fits, because of a wall beside it. `fitting_point(grid, target, half_extents)` gives the nearest place in the same cell where it does.

It tries the target itself, and the target shifted along x, along y, and along both. Shifting means: just far enough that the box stays inside the cell. A box wider than the cell goes to the middle of it, since it only fits when the neighbors leave room. The nearest place that is clear wins. So a wall on one side moves the box in one direction only, and a target that was fine comes back unchanged, to the bit.

## The search underneath

`shortest_clear_path(nodes, clear)` is the general part: give it points and a function that says whether you can go straight from one to the other, and it returns the shortest way from the first point to the second. This is Dijkstra's algorithm on a graph in which everything may be connected to everything.

Testing a line is the expensive part. So the function asks about a line only when it would make the best known way shorter. In the worst case the work still grows with the square of the number of points. That is why `max_nodes` exists. It counts the corners, not the points of the original route.

## Throws and edge cases

- **No route found** gives an empty result, and so does an obstacle that brings the corners above `max_nodes`. An empty route that goes in comes back empty too. Treat "empty" as "wait or plan anew".
- **An obstacle counts as near** when its center lies closer to a leg than the length of its corner distance plus one cell.
- **No place found** by `fitting_point` gives `std::nullopt`: the target lies outside the grid or in a blocked cell, or no place fits.
- Numbers that are not finite and negative sizes throw `std::invalid_argument`.
- Of two routes of equal length, the one found first wins, so the result is the same every time.
- The function you pass as `clear` must not change the points. An exception it throws comes through.
