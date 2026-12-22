# Moving boxes that stop instead of bounce

Some programs do not want bodies that bounce. The transport movers in i4sim glide over a floor and should simply stop in time, a hair's breadth from their neighbor, and slide along it if they can. This page describes the two functions that shorten the move of an upright box so that it keeps such a gap.

## Table of contents

- [Sliding instead of stopping](#sliding-instead-of-stopping)
- [One box and an obstacle](#one-box-and-an-obstacle)
- [Resting against something](#resting-against-something)
- [Two boxes that both move](#two-boxes-that-both-move)
- [Choosing gap and flush](#choosing-gap-and-flush)

[Math and physics](Engine-math-physics) · [Documentation index](Home)

## Sliding instead of stopping

Suppose a box wants to move diagonally, and there is an obstacle to its right. You could stop it at the obstacle. But then it also stops moving upward, although nothing is in the way there. A row of movers that brush past each other would all come to a halt.

So only the direction that is blocked is cut:

```text
   wanted                 allowed

          _/ |####           /   |####
       _/    |####          /    |####
    [ ]      |####        [ ]    |####
```

The box goes right only as far as the gap allows, and keeps its whole upward move. So it slides past.

## One box and an obstacle

`clear_box_move(offset, move, extent, gap, flush)` returns the part of `move` that is allowed.

- `offset` is the center of the box minus that of the obstacle.
- `extent` is the two half sizes added together, so the boxes touch when the offset equals it.
- `gap` is the distance to keep.

Take two boxes whose half sizes add up to 1 on both axes, a gap of 0.1, and an offset of (−2, 0): the box is 2 to the left. It wants to move (2, 1). It may come no closer than 1.1, so of the 2 to the right 0.9 remains, and the result is (0.9, 1).

The rule behind it: the forbidden region is the obstacle grown by the gap. A move that stays out of it, or only leaves it, comes back unchanged. A move that enters it is cut on *the axis on which it enters last*, because that is the side it arrives at. When both are equal, at a corner met exactly, y is cut. Every part of the result is the original part or a share of it, so a box never turns around.

A cut can steer a box toward an obstacle you had already handled. With several obstacles, repeat until nothing changes.

## Resting against something

A box that stands against a wall is, after rounding, sometimes a hair inside it. Treat that as an overlap and it sticks. `flush` is how deep still counts as "against it". Within that depth the box may not come closer, but it can slide along.

When does a box that rests against something count as having left? `flush_exit` offers two answers:

- **`moving_away`**, the default: as soon as it moves away, however little. There is a loophole. A box a hair inside on one axis that moves away by less than that hair is no longer guarded on the other axis, and can end up overlapping on both.
- **`at_touch`**: only when it is really out to touching. A box that starts outside the obstacle on at least one axis then never overlaps it on both axes by more than `flush`.

The default is the looser one because it keeps the results of existing programs. Take `at_touch` for something new.

A box that is already truly inside, as after a collision, loses only the part of its move that takes it further in, on the axis where it overlaps least.

## Two boxes that both move

`box_pair_time_of_impact(offset, move_a, move_b, extent, gap, flush)` does the same for two moving boxes. It cuts the move of one *relative* to the other and gives both the same share.

Say two boxes stand 3 apart, each wants to move 2 toward the other, and they may come no closer than 1.1. Together they want 4 and may do 1.9, a share of 0.475. So each moves 0.95.

- **They do not overlap.** A pair that starts apart on at least one axis does not enter the forbidden region during the step, up to the rounding of the offset.
- **They slide.** Only the axis on which they meet is cut. Cutting the whole move would make movers that slide along each other block each other, and a row of them would lock up.
- **Asking twice changes nothing.** The result put in again comes back to the bit. That lets a caller with many pairs go round until nothing changes, and then stop.
- **The order does not matter.** Swap the boxes and you get the same result, swapped.

When one box is part of several pairs, take the smallest share per axis.

## Choosing gap and flush

`gap` and `flush` are arguments because they depend on your unit. i4sim keeps 0.05 mm to a neighbor and 0.001 mm to a wall, both more than the rounding of a position on its largest floor.

You can leave `flush` out by passing the two centers instead of their offset. It is then derived from the size of the coordinates, two float epsilons of the largest one, and scales with your scene by itself ([rounding guards](Engine-simulation-tolerances#rounding-guards)).

Both functions throw `std::invalid_argument` for numbers that are not finite, a negative extent, gap or flush, and an unknown `FlushExit`. They are declared in [physics.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/physics.h). For a route around boxes instead of one move past them, see [routing a box](Engine-simulation-box-routes).
