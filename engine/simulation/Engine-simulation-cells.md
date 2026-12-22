# Dividing a world into cells and chunks

Not everything in a world is a body. Grass covers the whole ground, and terrain goes on for as far as you care to walk. This page describes two ways to divide a world into squares: one that keeps an amount in every small square, and one that makes large squares only where someone is looking. It also shows how to measure a dead end in a maze of such squares.

## Table of contents

- [An amount in every cell](#an-amount-in-every-cell)
- [Spreading without losing any](#spreading-without-losing-any)
- [A slice at a time](#a-slice-at-a-time)
- [Chunks around a view](#chunks-around-a-view)
- [How deep a dead end goes](#how-deep-a-dead-end-goes)
- [Throws and edge cases](#throws-and-edge-cases)

[Simulation](Engine-simulation) · [Documentation index](Home)

## An amount in every cell

In the lab Evo plants grow everywhere, in one place more than in another. That is not a list of plants but a layer: a number for every square of the ground. `CellGrid<T>` in [cell_grid.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/cell_grid.h) holds such a layer. You give it a box and the size of a cell, and ask for the cell of a point, the center of a cell, its neighbors, or its value.

Rows count upward and columns to the right. A point on the line between two cells belongs to the next one. A point outside the box has no cell. If the box is not a whole number of cells wide, the last column sticks out a little.

It is not meant for finding things. For that there are the [grid of boxes](Engine-math-physics-broad-phase#a-grid-of-boxes) and the [index of points](Engine-simulation-neighbors). Walls have [their own grid](Engine-math-physics-broad-phase#occupancy-grids).

## Spreading without losing any

Plants spread to the squares next to them. The obvious code multiplies each amount by a fraction and adds it next door. With fractions, a tiny bit is lost or gained in rounding every time, and after a million ticks there is grass from nowhere.

`spread(grid, share)` therefore works with whole numbers. Say a cell holds 10 and half of it spreads. Then a quarter of that half, 1.25, should go to each of the four neighbors. Rounded down that is 1 each, and 6 stay behind. What leaves one cell arrives in another, to the last grain. **The total never changes.**

At the edge of the grid a neighbor is missing, and its part simply stays. An amount too small to divide stays as well.

All amounts are read before anything moves. Otherwise grass would drift in the direction in which the cells are visited. The share is a fraction of two whole numbers, not a float, so the result is the same on every platform.

## A slice at a time

A large layer need not be updated completely in every tick. `grid.slice(parts, part)` cuts it into equal pieces, and `spread` can take one of them. With 60 parts and one part per tick, everything has had its turn after 60 ticks and no single tick is slow.

The slices come one after the other, so this is not exactly the same as spreading everything at once. The total still holds after each slice. Pass your own `scratch` list and spreading allocates no memory any more.

## Chunks around a view

Demo's world is too large to hold in memory. It is cut into squares of 32 by 32 units, *chunks*, and only those around the camera exist. Walk to the east and new ones are made there, while those in the west disappear. Come back and they are made again.

That works only if a chunk looks the same when it comes back. **The function that makes a chunk must give the same result for the same coordinates, every time.** Nothing checks this for you.

`ChunkCache` in [chunk_cache.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/chunk_cache.h) does the bookkeeping. `update(view, margin, generate)` makes what is missing within the view plus a margin of some chunks, and drops the rest. It makes all new chunks before it drops any. So if making one fails, everything is still as it was.

You set two limits:

- **How far the world goes.** Far from the origin floats are too coarse to place things finely.
- **How many chunks may exist at once.** Without that, someone who zooms out far enough fills the memory. An update that would need more throws before it changes anything.

Chunk (x, y) starts at x times the chunk size. A point on the border belongs to the chunk after it. A view that ends exactly on a border therefore also makes the next chunk.

## How deep a dead end goes

A maze game wants to put a gift where a detour pays off: at the closed end of a passage, and the rarest gift in the deepest one. So it needs a number for each dead end, not just a yes or no. Here the closed end is `a`:

```text
#######
#abcd##
####e##
#.....#
#######
```

From `a` there is one way on, through `b`, `c`, `d` and `e`. Below `e` the passage meets a junction, where you can go left or right. The dead end is the five cells before it.

`dead_end_length(end, most, open)` in [dead_end.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/dead_end.h) counts them. It gives 0 for a cell that is no dead end: a wall, a cell with more than one way out, or one with none. Only the closed end itself counts, so `c` gives 0 as well. Ways go to the four sides, never diagonally. A passage closed at both ends has no junction, so all its cells count.

**You pass a function that says whether a cell is open, not a grid.** A maze without an end is often held in memory only around the player. At the edge of that part a passage seems to stop, and its length would depend on where the player came from. Let `open` answer from the rule that makes the maze, for any cell of the world, and the same end always has the same length.

In such a maze a passage may also go on forever. `most` is where the counting stops, so **a result equal to `most` means "at least this long"**.

## Throws and edge cases

- A `CellGrid` has at most 2^24 cells, so a mistyped cell size throws at once instead of eating gigabytes.
- `cell_of` returns nothing for a point outside the box. Asking for a cell outside the grid throws `std::out_of_range`.
- A share must lie between 0 and 1. A negative amount or a wrong share throws before anything moves.
- The total of the grid must fit in the number type you choose; then every cell always does too.
- Several threads may read a chunk cache at once, but nothing else may happen during an update.
- `dead_end_length` throws `std::invalid_argument` when `most` is zero or less, whatever the cell. It never asks `open` about a cell more than `most` steps away.
