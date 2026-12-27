# Finding a mechanism in the simulation library

Before you write something yourself, look whether it is already here. This page goes through the simulation by question: what do you want to do, which file does it, and which page explains it.

## Table of contents

- [How the parts hang together](#how-the-parts-hang-together)
- [Calculating and colliding](#calculating-and-colliding)
- [Finding what is near](#finding-what-is-near)
- [Finding a way](#finding-a-way)
- [Steering and moving](#steering-and-moving)
- [Several agents together](#several-agents-together)
- [Choosing a move](#choosing-a-move)
- [Running a tick and storing it](#running-a-tick-and-storing-it)
- [Undoing a change](#undoing-a-change)

[Simulation](Engine-simulation) · [Documentation index](Home)

## How the parts hang together

```mermaid
flowchart LR
    Math["vectors and angles"] --> Bodies["bodies and collisions"]
    Math --> Near["what is near"]
    Near --> Bodies
    Bodies --> Ways["finding a way"]
    Bodies --> Steer["steering"]
    Steer --> Group["agents together"]
    Bodies --> Group
    Tick["the tick and its records"]
    Search["choosing a move"]
    Math --> Tick
    Math --> Search
```

*Takeaway:* nearly everything rests on the vectors, the bodies are the hub of all that moves, and the parts of a tick hardly need the rest.

All files are in [include/kinetra/simulation](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation). A `.cpp` file has the name of its header, with two exceptions: `priority_steering.cpp` belongs to `steering.h`, and `avoidance_guarantee.cpp` to `avoidance.h`.

## Calculating and colliding

**A direction, a distance, an angle, a box around something, the top of a rise.** [math.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/math.h), explained in [vectors, angles and aiming](Engine-math-physics-vectors).

**Bodies that fall, bump and bounce.** [physics.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/physics.h) holds bodies, the world, contacts, sweeps, and moves of a box with a gap. Start at [math and physics](Engine-math-physics).

**How far apart, how deep, when do they meet, do these cover that.** [geometry.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/geometry.h), in [distance and time of impact](Engine-math-physics-shapes).

**How far a ramp, a bowl or a rail is in 3D.** [solid3.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/solid3.h), in [solid shapes in 3D](Engine-math-physics-solids). **A speed bump or a rounded wedge from its sizes.** [rounded_ridge.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/rounded_ridge.h), in [a ridge with a round top](Engine-math-physics-solids#a-ridge-with-a-round-top). **What is near or hit among many of them.** [solid_scene.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/solid_scene.h), in [many solids in one scene](Engine-math-physics-solid-scene). **A board that rides, jumps and slides over them.** [rolling_body.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/rolling_body.h), in [a body on four wheels](Engine-math-physics-rolling-body). **Turning in space, and a bending arm.** [quaternion.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/quaternion.h), in [turning in 3D](Engine-math-physics-turning).

**A chance value that is the same everywhere, and storing the generator behind it.** [random.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/random.h), in [same seed, same run](Engine-simulation-determinism).

## Finding what is near

**Which boxes may touch.** [spatial_grid.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/spatial_grid.h) for a single tick, [broad_phase.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/broad_phase.h) for answers that last several, and [collision_grid.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/collision_grid.h) for walls drawn as cells. All three are in [finding what may touch](Engine-math-physics-broad-phase).

**Which points are close, and which form a group.** [point_index.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/point_index.h) and [clusters.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/clusters.h), in [points near each other](Engine-simulation-neighbors).

**An amount per square, or a world made in pieces.** [cell_grid.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/cell_grid.h) and [chunk_cache.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/chunk_cache.h), in [cells and chunks](Engine-simulation-cells).

**Smooth lines through the high squares of a grid.** [ridge_lines.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/ridge_lines.h), in [lines in a grid](Engine-simulation-ridge-lines).

**How deep a dead end in a maze goes.** [dead_end.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/dead_end.h), in [how deep a dead end goes](Engine-simulation-cells#how-deep-a-dead-end-goes).

## Finding a way

**A route for a circle between obstacles.** [navigation.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/navigation.h). **For a box on a grid with busy and quiet cells.** [weighted_grid.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/weighted_grid.h). **For many agents to one goal.** [distance_field.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/distance_field.h). **Walls that change while you plan.** [occupancy_raster.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/occupancy_raster.h). All four are in [navigation](Engine-navigation).

**Whether two places on a grid are cut off from each other.** [grid_areas.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/grid_areas.h), in [which parts of a grid are connected](Engine-navigation-grids-areas).

**Following a route, and rounding its corners.** [route_follower.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/route_follower.h) and [path_smoothing.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/path_smoothing.h), also in [navigation](Engine-navigation-following).

**A detour past other boxes.** [box_route.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/box_route.h), in [routing a box around boxes](Engine-simulation-box-routes).

**A route that knows when each place is free.** [roadmap.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/roadmap.h) and [reservations.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/reservations.h), in [planning in space and time](Engine-simulation-reservations).

## Steering and moving

**Toward a goal, avoiding what is in the way.** [steering.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/steering.h) and [avoidance.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/avoidance.h). Navigation has a page part on [each way of steering](Engine-navigation-planning#scale-and-limits), so you can choose one.

**As a flock, or in a formation.** [flocking.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/flocking.h) and [slot_tracking.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/slot_tracking.h), in navigation as well.

**A creature that has to turn before it can go somewhere.** [heading_body.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/heading_body.h), in [a body that must turn](Engine-simulation-heading).

## Several agents together

**Two that meet head-on.** [passing.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/passing.h) calculates, [passing_coordinator.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/passing_coordinator.h) keeps track of the agreement. **Who is stuck.** [stall_detector.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/stall_detector.h) and [progress_windows.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/progress_windows.h). **Who goes first and who steps aside.** [right_of_way.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/right_of_way.h) and [make_way.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/make_way.h). **One at a time through a crossing.** [traffic.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/traffic.h). [Navigation](Engine-navigation) explains them all.

**Who takes which job, and who waits for whom in a circle.** [assignment.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/assignment.h) and [graph.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/graph.h), in [dividing work and finding deadlocks](Engine-simulation-fleet).

## Choosing a move

**The best move in a game with turns.** [game_search.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/game_search.h) looks at everything up to a depth ([searching a game](Engine-simulation-game-search)); [monte_carlo_search.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/monte_carlo_search.h) plays samples ([Monte Carlo](Engine-simulation-monte-carlo)).

**Hunters and a fugitive.** [pursuit_game.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/pursuit_game.h) is that game, ready to search ([the pursuit game](Engine-simulation-pursuit)), and [retrograde.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/retrograde.h) solves a small game completely ([solving a game backwards](Engine-simulation-retrograde)).

## Running a tick and storing it

**The order within a tick, moods, events, contacts.** [pipeline.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/pipeline.h), [state_machine.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/state_machine.h), [events.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/events.h) and [contacts.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/contacts.h), in [building a tick](Engine-simulation-tick).

**How many ticks a frame runs.** [clock.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/clock.h), with the [clocks of the runtime](Engine-runtime-clocks).

**When something repeats, or lasts a while.** [schedule.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/schedule.h), in [rules that repeat](Engine-runtime-clocks#rules-that-repeat-or-last-a-while).

**Arrows in a paused simulation.** [diagnostic_record.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/diagnostic_record.h), in [looking at a paused simulation](Engine-simulation-diagnostics).

**Comparing two runs, storing one, and logging.** [fingerprint.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/fingerprint.h), [snapshot.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/snapshot.h), [state_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/state_text.h), [exact_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/exact_text.h) and [log.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/log.h). [Troubleshooting](Work-workbench) shows them at work.

## Undoing a change

Somebody who edits a map moves a wall, sees that it was better before, and wants to go back. `UndoHistory` in [undo_history.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/undo_history.h) remembers whole values, so nobody has to write the reverse of every change:

```cpp
kinetra::UndoHistory<Map> history(map, 50);
history.record(changed);  // after each change
if (history.undo())
    show(history.current());
```

- **The bound counts the steps back.** Here `undo` can go back at most 50 times; a further `record` drops the oldest value. With a bound of 0 only the current value is kept.
- **A new change after an undo ends the old future.** `record` throws away everything that `redo` could still have brought back.
- **At either end nothing happens.** `undo` and `redo` then return false and leave the current value alone. `can_undo` and `can_redo` tell it beforehand, for a button that should look switched off.
- **`clear` forgets the steps and keeps the current value,** so after opening another file, `record` its value and then `clear`.

Every step is a full value, so count the memory of a large one. The type only has to be movable.
