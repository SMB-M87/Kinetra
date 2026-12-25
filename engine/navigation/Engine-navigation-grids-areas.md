# Which parts of a grid are connected

A wall right across a floor cuts it in two. A mover on one side never reaches a goal on the other, but a planner finds that out only after it has searched everything within reach. When many movers can choose from many goals, that is a lot of searching for "no". This page shows how to divide the floor into its separate parts once, and then answer that question by comparing two numbers.

## Table of contents

- [One number for each part](#one-number-for-each-part)
- [What the numbers promise](#what-the-numbers-promise)
- [Grouping movers and goals](#grouping-movers-and-goals)
- [When a wall changes](#when-a-wall-changes)
- [Invariants and contracts](#invariants-and-contracts)

[Planning a route on a weighted grid](Engine-navigation-grids) · [Navigation and steering](Engine-navigation) · [Documentation index](Home)

## One number for each part

Take a floor of five by three cells, where `#` is a wall. On the right each open cell carries the number of its part:

```text
. . # . .        0 0 # 1 1
. . # . .        0 0 # 1 1
. # . . .        0 # 1 1 1
```

Such a part is an *area*: all open cells that you can walk between by crossing the sides of cells. The bottom row shows why corners do not count. The open cell in the middle touches the left part only at a corner, between two walls, and a body with a size does not fit through that. So it belongs to the right part.

`GridAreas(grid)` works this out for a [weighted grid](Engine-navigation-grids). `area(position)` gives the number of the area at a place, and `area(cell)` that of a cell. `count()` tells how many areas there are. A wall, or a place off the grid, has no area and gives −1.

Weights do not divide a floor. A very expensive cell is still a way through.

## What the numbers promise

The answer works in one direction only:

- **Different numbers, or a −1 at either end, mean no.** `path()` gives an empty route and `clear()` is false, under both [rules for ties](Engine-navigation-grids#routes-of-equal-cost).
- **The same number means perhaps.** The areas do not know how wide a mover is, and an opening of one cell stops a box that is wider. Only `path()` can tell.

So use the areas to skip hopeless questions, and let the planner answer the rest.

*The rule:* the "no" holds for a body with a size. Each half extent must be more than 4 × the `float` epsilon × the length of the floor along that axis, which is about 0.00005 on a floor of 100. Below that, rounding can lose the size of the body, and `clear()` may let it slip through a corner between two walls. A point has no size at all, so do not use the areas to predict `clear()` for one.

## Grouping movers and goals

The numbers run from 0 to `count() - 1` without gaps, so they can serve as an index. Here each area gets its own list of goals, and a mover looks only at the list of its own area:

```cpp
const GridAreas areas(grid);
std::vector<std::vector<Vec2>> goals_in(std::size_t(areas.count()));
for (const Vec2 goal : goals)
    if (const int area = areas.area(goal); area >= 0)
        goals_in[std::size_t(area)].push_back(goal);
```

Check for −1 before you use the number as an index. A mover or a goal without an area has no route at all.

## When a wall changes

`GridAreas` is a copy of the answer, and does not follow the grid. After `block()`, or after the grid was restored from a [saved state](Engine-navigation-state), make it again: `areas = GridAreas(grid)`. It has no saved state of its own, because the grid holds everything it needs.

Making it visits every cell once. That took 0.2 ms for 100 by 100 cells and 24 ms for the largest grid, a million cells, in one measurement on a shared machine. So change all the walls first, and then make it once. Asking for an area takes the same short time on any grid.

One new wall can change the number of every area after it. Do not keep a number longer than the `GridAreas` it came from.

## Invariants and contracts

- The numbers rise with the lowest cell of each area, so the same walls always give the same numbers.
- `area(position)` is the area of the cell that the grid's own `cell(position)` names. A place on the edge between two cells belongs to the one toward +x or +y.
- Nothing here throws for a bad place: a cell number out of range and a position that is not finite give −1. `clear()` does throw for a position that is not finite.
- A `GridAreas` made without a grid is empty: `count()` is 0 and every area is −1. So it can be a member that is filled later.

The code is in [grid_areas.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/grid_areas.h) and [grid_areas.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/grid_areas.cpp), and the tests are in [grid_areas_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/grid_areas_tests.cpp).
