# The same behavior in millimeters and in meters

Does a simulation behave the same in millimeters as in meters? It should: the choice of a unit is not a law of nature. Yet many programs contain a small number, such as 0.001, that is "almost nothing" in one unit and quite a lot in another. This page tells what you must scale along when you make a scene larger or smaller, and how the tests catch a forgotten number.

## Table of contents

- [The exact rule](#the-exact-rule)
- [What to scale](#what-to-scale)
- [Thresholds that are easy to forget](#thresholds-that-are-easy-to-forget)
- [How it is tested](#how-it-is-tested)

[Simulation](Engine-simulation) · [Documentation index](Home)

## The exact rule

Make every length and every speed in a scene 8 times as large and leave the time alone. Then every position, length and speed in the result is 8 times as large, and every time, angle and decision is the same. **Not roughly: to the bit.**

That works because 8 is a power of two. A float consists of digits and a power of two, so multiplying by 8 only changes that power and leaves the digits alone. Nothing is rounded. With a factor of 10 you would get about the same, but not exactly.

An exact rule makes a sharp test. If a single bit differs, some number in the code has a hidden unit. The only exceptions are numbers so large or so small that a float cannot hold them.

## What to scale

**Scale along** everything that contains a length: sizes, distances, speeds, accelerations, gravity, the size of grid cells, clearances and margins.

**Leave alone** times, counts, angles, turning speeds, shares between 0 and 1, masses and materials.

**Scale the other way** a gain "per unit of length", such as the push of `TangentSteering`.

Defaults are the trap. A default like "cells of 4 units" does not scale by itself. As soon as your world has another scale, pass your own values, in particular the cell size of `World` and the grids, the radii in `Steering` and `AvoidanceSettings`, and the resolution of `Navigation`.

There is a lower limit. Sizes and polygon edges below 0.0001 are refused, and so are polygons with an area below 10^-8. A scene that you shrink too far throws instead of giving nonsense.

## Thresholds that are easy to forget

These settings contain a length or speed that you would not think of right away. First there are the six [contact settings](Engine-math-physics-contacts#contact-settings), from the overlap that is left in place to the slowest meeting that bounces. The others belong to steering and planning:

| Threshold and default | Setting | What it decides |
| --- | --- | --- |
| Push range, 10 | `PrioritySteering::push_range` | From how close a neighbor pushes you away |
| Push normal distance, 0.01 | `PrioritySteering::push_normal_distance` | When two centers count as the same point |
| Push gain, 0.1 per unit | `TangentSteering::push_gain` | How hard a gap pushes; scale it the other way |
| Least slowing radius, 0.01 | `TangentSteering::min_slow_radius` | Where slowing down at the goal begins at the latest |
| Degenerate distance, 0.00001 | `TangentSteering::degenerate_distance` | Which neighbors are skipped as too close |
| Parallel speed, 0.000001 | `Steering::parallel_speed` | When two movers count as moving in parallel |
| Minimum avoidance speed, 0.00001 | `Steering::min_avoidance_speed` | Below which speed `steer` does not avoid |
| Velocity tolerance, 10^-6 | `AvoidanceSettings::velocity_tolerance` | Which velocities still count as allowed |
| Disc line tolerance, 10^-6 | `AvoidanceSettings::disc_line_tolerance` | When a situation has no solution; a speed *squared* |
| Feasibility tolerance, 0.00001 | `AvoidanceSettings::feasibility_tolerance` | Whether the result is reported as feasible |
| Lookahead, 2 | `route_target` on a `Navigation` | How far past a corner an agent aims |

The first four of these say something about your world, and so does the lookahead. The rest only absorb rounding. For those there is an easier way: let Kinetra [derive them from the size of the numbers](Engine-simulation-tolerances#rounding-guards), and they scale along by themselves.

The velocity tolerance needs the most attention. At speeds of thousands of units per second the rounding is larger than its default. An agent then takes or refuses a velocity by accident.

## How it is tested

Two suites, `kinetra_scaling_bodies` and `kinetra_scaling_motion`, run each mechanism normally and at a quarter, 8 times and 1,024 times the size, and compare the bits. Both are built a second time with the derived tolerances and without scaling those.

Nearly everything that calculates with lengths is covered: contacts, sweeps, a world step, the grids, the planners, all steering functions and the coordination between agents. `MakeWay`, `RightOfWay`, `TrafficGate`, `ChunkCache` and the clocks were only read through, because they contain no lengths other than their parameters.

**When you add a constant with a length in it**, make it a setting with today's value as its default. Add a case in which that one number decides, and scale it there. For the two floors in the contact settings and the parallel speed no such case has been found; the suites pass them scaled, but would not notice if they stopped mattering.

A trap when you write such a test: the compiler may compute one of the two runs beforehand, with other rounding. `opaque()` in [scaling.h](https://github.com/SMB-M87/Kinetra/blob/main/tests/scaling.h) prevents that. The background is in the [test design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-test-foundation#d13-which-metamorphic-relations-are-exact-gates).
