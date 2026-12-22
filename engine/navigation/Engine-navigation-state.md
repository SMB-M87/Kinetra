# Moving the origin and saving navigation state

Two things happen to a running world from outside. It may be moved as a whole, because numbers far from zero become coarse. And it may be saved and loaded. The parts that remember something between steps must take part in both. This page tells which parts can, and what to do about the others.

## Table of contents

- [Why move the origin](#why-move-the-origin)
- [What moves along](#what-moves-along)
- [What cannot be moved](#what-cannot-be-moved)
- [Saving and loading](#saving-and-loading)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## Why move the origin

A `float` has a fixed number of digits. Near zero it can tell apart very small distances. At 32,768 units from zero its steps are 1/256 of a unit, more than a contact between two bodies may be off. In an endless world, such as Demo's terrain, movers would begin to shake far from the start.

The way out is to keep the numbers small. When the view has gone far enough, the game shifts the origin by a whole number of chunks. Everything gets another position, and nothing really moves. Every part that remembers a position has to shift along.

## What moves along

`translate(offset)` shifts what a part remembers. The offset is the old origin minus the new one.

| Part | What shifts | What stays |
| --- | --- | --- |
| `PassingCoordinator` | Entries, exits, reserved space, braking points | Agreements, their numbers, waits and retry delays |
| `RouteFollower` | The goal and the points of the route | The time until the next plan |

The rules are the same for both. Each number is changed by one addition. Where the offset is zero nothing changes, not even the sign of a zero, so a shift to the east leaves the north untouched. An offset that is not a finite number throws, before anything changes.

**This is exact if you choose your chunks well.** A chunk of 32 units is a power of two. On a grid that is coarse enough, a shift by whole chunks does not round. Then the run goes on, bit for bit, as if it had always been at the new place. A replay therefore gives the same result with a shift and without.

`World` has no `translate`. Set the positions of its bodies yourself; it notices when a fixed body has moved. Points that the game keeps, such as the home of a mover, are the game's to shift.

## What cannot be moved

Some parts remember positions, but have no `translate`: `StallDetector`, `ProgressWindows`, `RightOfWay` and `MakeWay`. For them a shift looks as if each mover suddenly got another goal. They stay safe, but they forget:

- the **stall detector** ends running episodes and starts to watch anew;
- the **right of way** that somebody holds ends;
- **making way** cancels the running requests;
- the **window** in which the shift falls does not count as waiting.

None of the labs that use them shifts its origin, so this has not been a problem. If yours does, expect a mover to count as stuck later than it should after each shift.

## Saving and loading

Parts that change while running can write their state with `store_state()` and read it back with `restore_state()`. After loading, a part behaves exactly as the one that was saved. These can do it:

- `RouteFollower`, `PassingCoordinator`, `StallDetector`, `ProgressWindows`;
- `RightOfWay`, `MakeWay`, `TrafficGate`;
- `OccupancyRaster`, and the `SteeringForces` of priority steering.

The *settings* are not in the text. Make the object with the same settings first, and then load into it. Text that `store_state` did not write throws `std::runtime_error`.

What a saved world looks like, and how it is used to find a fault, is on the [workbench page](Work-workbench#fingerprints-and-snapshots).
