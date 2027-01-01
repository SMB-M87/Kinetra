# Finding quickly which bodies may touch

A thousand bodies make half a million pairs, and almost none of them touch. Testing all of them closely, many times per second, is hopeless. So a cheap first look throws out nearly everything, and only what is left gets the careful test. That first look is called the *broad phase*. This page describes the tools for it, and the one for walls drawn on a grid.

## Table of contents

- [A grid of boxes](#a-grid-of-boxes)
- [Remembering the last tick](#remembering-the-last-tick)
- [One body, many ticks](#one-body-many-ticks)
- [Occupancy grids](#occupancy-grids)
- [Edge cases](#edge-cases)

[Math and physics](Engine-math-physics) · [Documentation index](Home)

## A grid of boxes

Draw an upright box around every body and lay squares over the world. Each square remembers which boxes lie in it. To find what is near a place, look only in the squares there.

[SpatialGrid](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/spatial_grid.h) does this. `rebuild(bounds)` stores the boxes; `query(area)` gives the numbers of the boxes that overlap an area, in rising order and without repeats. Touching counts. A result here means "may touch": the boxes overlap, the shapes inside them perhaps not.

Two things to know when you use it:

- **Rebuild it when the boxes change.** It cannot be updated a little.
- **Choose the size of the squares near the size of a typical box.** Too small and every box lies in many squares; too large and every square holds many boxes. It changes only the speed, never the answer. The default is 4 units.

With a handful of boxes the grid skips the squares and just tests every box, because that is faster.

**An area far larger than the world.** Sometimes you ask about everything a body could reach, and that can be kilometers on a floor of a few meters. Such an area spans more squares than the grid accepts, and the query throws. For an index that gets such questions, pass `OversizedQuery::scanned` to the constructor. An area over the limit, even an infinite one, is then answered by testing every box: the same exact answer, only slower. The default, `OversizedQuery::rejected`, throws, so that a mistake in an area shows.

A `World` keeps two of these, one for bodies that move and one for bodies that do not. You need the tools below only when you move bodies yourself, as i4sim does.

## Remembering the last tick

From one tick to the next bodies hardly move. The classes in [broad_phase.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/broad_phase.h) use that: each keeps what it found last time and only repairs it. What they return is always exactly what the plain calculation would return. So you can put one in anywhere without changing a result.

**All overlapping pairs.** `OverlapSweep::pairs(boxes)` sorts the boxes by their left side and walks along them. It keeps the order for the next call, when it is still almost right. Boxes stacked above each other are all compared, because the walk goes along x only.

**The box around a body.** The upright box around a tilted one takes a sine and a cosine. `BoundsCache::of(id, body)` remembers it until the body moves or turns. The number must mean the same body every time, and numbering from zero without gaps keeps the storage small.

**Neighbors for guaranteed avoidance.** `SweptNeighbors::pairs` gives the pairs of agents that could come too close within one update. [Guaranteed avoidance](Engine-navigation-guarantee) needs exactly those. More neighbors do no harm; a missing one would.

## One body, many ticks

A body that asks every tick "what is near me?" gets nearly the same answer each time. `WideQuery` asks the grid once for a somewhat larger area and answers later questions from that list, as long as they stay inside it.

- `candidates` returns the kept list: everything that may matter, and some more. You test each one yourself.
- `query` returns exactly what the grid would have returned.

The extra margin is called `slack`. More slack means asking less often but testing more candidates. A good value is the distance a body covers in the number of ticks one answer should last. Keep one `WideQuery` per body and per grid, and call `clear()` after the grid is rebuilt; it cannot notice that itself.

These classes keep storage between calls, so use one per thread.

## Occupancy grids

In a maze of square blocks the walls are not bodies but a table: this cell is solid, that one is free. A [CollisionGrid](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/collision_grid.h) is a view on such a table. It copies nothing, so the cells must stay alive as long as you use it. Rows count upward along y, columns along x, from an origin you choose.

- `segment_grid(start, end, grid)` follows a line and gives the fraction at which it first meets a solid cell. Outside the grid counts as solid. This answers "can this enemy see the player?". For a list of the cells under a line, use the [weighted grid](Engine-navigation-grids#the-cells-under-a-line).
- `collide_grid(body, grid)` pushes a body out of every solid cell it overlaps, in eight passes. Here, outside the grid is *not* solid.
- `grid_cell` gives the cell of a position and `grid_cell_center` the way back. A position on an edge belongs to the cell after it, and left of the origin the numbers go negative.
- `grid_length(cells, cell_size)` gives the length of that many cells, for example when an editor resizes a floor. Multiplying yourself can round just too short, and the floor then counts a cell less. This length always counts back to the same number, up to `max_grid_length_cells` (2^23). It holds for a count that rounds down, as `grid_cell` and the [weighted grid](Engine-navigation-grids) do.

If the table also has to serve a route planner, let an [occupancy raster](Engine-navigation-grids#walls-and-routes-in-step) own it.

## Edge cases

- One box may cover at most 100,000 squares, at most 10^9 squares from the origin. That keeps a single broken box from eating all memory. `rebuild` refuses such a box, or one that is not finite or is inside out, and keeps the previous grid.
- The same limits hold for the area of a query, unless the grid was made with `OversizedQuery::scanned`. An area that holds a NaN or is inside out throws either way. A query that throws leaves your result list as it was.
- `OverlapSweep` never refuses a box. A box with a NaN overlaps nothing.
- Lists returned as a view are valid until the next call or rebuild.
- `WideQuery` throws for a negative or nonfinite slack. When only the widened area is too large for a grid that rejects it, it asks for the exact area and keeps nothing. A grid that scans answers the widened area too, and that list is kept.
- Every grid function throws when the number of cells does not equal rows times columns, or when the cell size is not finite and positive. `grid_length` also throws for a negative count, for more than 2^23 cells, and for a length no float can hold.
