# Simulation

The headless half of Kinetra (`Kinetra::Simulation`). Applications such as those in Kinetra-Lab link it to move bodies and agents without a window, so their rules can be tested in plain unit tests.

## Table of contents

- [Purpose and scope](#purpose-and-scope)
- [Concepts](#concepts)
- [Structure](#structure)
- [How it works](#how-it-works)
- [Invariants and contracts](#invariants-and-contracts)
- [Changing this module](#changing-this-module)
- [Tests](#tests)
- [Open points](#open-points)

[Project overview](Project-overview) · [Documentation index](Home)

## Purpose and scope

Reusable motion mechanisms: what happens when bodies touch, how an agent finds a route and steers along it, how agents pass or yield, who may enter a shared zone first, a game search that decides against an opponent (alpha-beta, or Monte Carlo tree search where the tree is too wide), a pursuit game on a graph with its exact values by retrograde analysis, and the parts a tick is built from (clocks, a pipeline of systems, states, events, new contacts and debug diagnostics). It depends only on the C++ standard library.

Not here: drawing, input and windows ([runtime](Engine-runtime-module); Simulation does not link it), and every application policy: world generation, goal selection, retry and replanning schedules, update rates, AI decisions and unit conversion ([responsibility map](Engine-architecture#responsibility-map)).

## Concepts

| Term | Meaning |
| --- | --- |
| World units | The length unit of positions and sizes. The engine never fixes it; i4sim works in millimeters |
| Time units | Physics uses seconds. `avoid_collisions`, `priority_steer` and `tangent_steer` take any time unit the caller uses consistently, such as ticks; every setting with a time in it is then in that unit too |
| World space | Y points up; positive angles rotate counterclockwise, in radians |
| Body | A value type: a shape (`circle`, `box` or convex `polygon`) with a motion mode (`fixed`, `controlled`, `dynamic`). In a `World` its identity is a `BodyHandle` |
| Contact | Normal (from the first body toward the second), point and penetration of two touching bodies |
| Broad phase | Cheap bounding-box overlap that limits which pairs get an exact test |
| Tick system | A type with `run(Context&)` on the application's own context; `Pipeline` runs a fixed list of them |
| Forces, aids | For the debug views: the parts of a body's acceleration, and what its steering took into account (where it looked, what it wanted, which neighbor it answers) |

## Structure

The headers fall into four areas. In each diagram an arrow runs from a header to a header it includes, as its `#include` lines say; a header drawn in two diagrams links them.

**Geometry and bodies.** Everything rests on `math.h`; `physics.h` is the hub of the bodies.

```mermaid
flowchart LR
    Grid["spatial_grid.h"] --> Math["math.h"]
    Points["point_index.h"] --> Math
    Clusters["clusters.h"] --> Math
    Chunks["chunk_cache.h"] --> Math
    Heading["heading_body.h"] --> Math
    Physics["physics.h<br/>Body, World, sweeps, box moves"] --> Grid
    Geometry["geometry.h<br/>GJK, EPA, time of impact"] --> Physics & Math
    CGrid["collision_grid.h"] --> Physics
    Cells["cell_grid.h"] --> CGrid & Math
    Broad["broad_phase.h"] --> Physics & Grid & Math
```

`broad_phase.h` also includes `avoidance.h`, for the swept bounds of guaranteed avoidance. `clusters.cpp` builds on `PointIndex`, but its header needs only `math.h`.

**Search and planning.**

```mermaid
flowchart LR
    BoxRoute["box_route.h"] --> WGrid["weighted_grid.h"]
    Roadmap["roadmap.h"] --> WGrid
    Field["distance_field.h"] --> WGrid
    Raster["occupancy_raster.h"] --> WGrid
    Reserve["reservations.h<br/>reservations, SIPP"] --> Roadmap
    Carlo["monte_carlo_search.h"] --> Search["game_search.h"]
    Carlo --> Random["random.h"]
    Pursuit["pursuit_game.h"] --> Search
    Pursuit --> Graph["graph.h"]
    Pursuit -.->|"is a RetrogradeGame"| Retro["retrograde.h"]
```

Besides `math.h`, `box_route.h` includes `physics.h`, `occupancy_raster.h` includes `collision_grid.h`, and `reservations.h` includes `geometry.h` and `spatial_grid.h`. `pursuit_game.h` does not include `retrograde.h`: the dotted arrow is the concept it meets, so retrograde analysis runs on it. `assignment.h` stands alone.

**Navigation, steering and coordination.**

```mermaid
flowchart LR
    Nav["navigation.h"] --> Physics["physics.h"]
    Steer["steering.h"] --> Avoid["avoidance.h"] & Encounter["encounter.h"] & Physics
    Avoid --> Encounter
    Coord["passing_coordinator.h"] --> Passing["passing.h"]
    Passing --> Physics
    Coord --> Physics
    Right["right_of_way.h"] --> Stall["stall_detector.h"]
    Stall --> Physics
    Smooth["path_smoothing.h"] --> Follower["route_follower.h"]
```

`passing_coordinator.h` also includes `spatial_grid.h`, and `path_smoothing.h` includes `collision_grid.h`. `flocking.h`, `make_way.h`, `slot_tracking.h`, `progress_windows.h` and `route_follower.h` include only `math.h`, and `traffic.h` no simulation header at all.

**Core of a tick and diagnostics.**

```mermaid
flowchart LR
    Diag["diagnostic_record.h"] --> Pipe["pipeline.h"]
    Diag --> Physics["physics.h"]
    Snap["snapshot.h"] --> Exact["exact_text.h"] & Finger["fingerprint.h"] & Log["log.h"]
    StateText["state_text.h"] --> Exact
    StateText --> Math["math.h"]
    Exact --> Math
    Finger --> Math
    Random["random.h"] --> Portable["detail/portable_math.h"]
```

`clock.h`, `state_machine.h`, `events.h`, `contacts.h`, `pipeline.h` and `log.h` include no other simulation header, so a consumer can take one without the rest. The mechanisms that store their state name `StateWriter` and `StateReader` without including `state_text.h`; their `store_state()` and `restore_state()` are all defined in `state.cpp`.

*Takeaway:* geometry rests on one header, physics is the hub of bodies and steering, and the parts of a tick stand alone.

| Public header | Responsibility |
| --- | --- |
| [math.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/math.h) | Vectors, segments, bounds (`Aabb`, moved out by a margin or merged with another), angles and polylines; `sin`, `cos`, `exp`, `atan2`, `asin` that round the same on every C library |
| [spatial_grid.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/spatial_grid.h) | Rebuildable AABB index with sorted, unique results |
| [point_index.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/point_index.h) | Rebuildable index of points: `SpatialGrid`'s results for points, for less, and every close pair or every point's neighbors in one pass |
| [clusters.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/clusters.h) | `proximity_clusters()`: the connected components of points joined within a reach, by union-find over the point index's close pairs; per cluster its count, center and bounds, largest first, and a label per point |
| [cell_grid.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/cell_grid.h) | `CellGrid<T>`: a value per square cell over a box, row-major, with the cell of a point, centers, neighbors and slices; `spread()` moves a share of integer amounts to the four neighbors with the sum kept exactly |
| [physics.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/physics.h) | Body validation, contacts, impulses, sweeps, `World` with handles and sleep; box moves outside `World` |
| [geometry.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/geometry.h) | Convex shapes by support functions, Minkowski sums and rounded forms; distance and closest points (GJK), penetration (EPA) and time of impact of turning bodies (conservative advancement) |
| [broad_phase.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/broad_phase.h) | `BoundsCache`, `OverlapSweep`, `WideQuery` |
| [collision_grid.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/collision_grid.h) | Bodies and segments against an occupancy grid; cell of a position and back |
| [chunk_cache.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/chunk_cache.h) | The resident chunks of a world generated around a view |
| [navigation.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/navigation.h) | A* and Theta* over swept circular clearance, string pulling, `route_target` |
| [weighted_grid.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/weighted_grid.h) | Congestion-weighted A* and Theta* with a rectangular footprint; merged free-space borders |
| [distance_field.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/distance_field.h) | Travel time to one goal from every cell of a `WeightedGrid` by fast marching, and its descent as a flow field |
| [box_route.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/box_route.h) | A box's grid route around other boxes; where a box fits in a cell |
| [roadmap.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/roadmap.h) | A graph of positions and straight moves; the roadmap of a footprint on a `WeightedGrid`, any-angle within a sight range |
| [reservations.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/reservations.h) | Reservations of trajectories in continuous space and time, their blocked departures, and SIPP on a roadmap |
| [occupancy_raster.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/occupancy_raster.h) | A raster of walls whose planner and collision view follow every write |
| [route_follower.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/route_follower.h) | One mover's trip along a route; planner and target policy are parameters |
| [path_smoothing.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/path_smoothing.h) | Shortcutting, the funnel over a corridor of cells, a centripetal Catmull-Rom spline, Chaikin corner cutting and fillets of a turn radius, checked span by span; `smoothed()` as a planner and the `pursuit` target policy |
| [steering.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/steering.h) | `steer`, `priority_steer`, `reciprocal_steer`, `tangent_steer` and their diagnostic variants |
| [flocking.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/flocking.h) | `flock_forces`: Reynolds' separation, alignment and cohesion over a boid's mates, and `contain()`, a steering back inside a box ([contract](Engine-navigation#flocking)) |
| [heading_body.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/heading_body.h) | `HeadingBody` and `step_heading_body`: a body that faces a heading, under thrust along it, a turn limited in rate and lagging by a time, and linear drag that differs forward and across |
| [slot_tracking.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/slot_tracking.h) | `track_slot`: the velocity that holds a moving formation slot, the slot's own plus a gain times the offset |
| [avoidance.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/avoidance.h) | ORCA-style velocity selection under limits, with hard constraints that keep agents apart by construction (`AvoidanceGuarantee::hard`, `guarantee_bounds`); `first_contact` |
| [passing.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/passing.h), [passing_coordinator.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/passing_coordinator.h) | Head-on conflict timing and lanes; the lifecycle of passing plans |
| [stall_detector.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/stall_detector.h) | Episodes of sustained lack of progress and their evidence |
| [progress_windows.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/progress_windows.h) | Waiting by net displacement over fixed windows of simulated time, the same at every step |
| [right_of_way.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/right_of_way.h) | A temporary right of way for a stalled, pushed or opposed mover |
| [make_way.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/make_way.h) | Temporary yielding trips, checked refuges and return |
| [traffic.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/traffic.h) | Occupancy-aware FIFO admission to one conflict zone |
| [graph.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/graph.h) | Strongly connected components (iterative Tarjan, numbered by the edge set alone) and a `WaitForGraph` whose cycles are deadlocks |
| [assignment.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/assignment.h) | Rectangular min-cost assignment (Hungarian method) with excluded pairs and a fixed tie-break |
| [game_search.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/game_search.h) | Minimax with alpha-beta, iterative deepening, a transposition table and a node budget over a `SearchGame`; `ZobristKeys` from a fixed seed |
| [monte_carlo_search.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/monte_carlo_search.h) | Monte Carlo tree search (UCT) over a `SearchGame` with an iteration budget, playouts from the caller's `std::mt19937` or the game's own policy |
| [pursuit_game.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/pursuit_game.h) | `PursuitGame`: pursuers and an evader on an undirected graph, rounds by speed in quarters, capture by the caller's test, a territory evaluation in integers; a `SearchGame` and a `RetrogradeGame` |
| [retrograde.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/retrograde.h) | `retrograde_analysis` of a numbered `RetrogradeGame`: moves to the attacker's win under best play, or `retrograde_never`, two bytes per state |
| [clock.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/clock.h) | `FixedClock`, `TickClock`, `RunClock`, `TickBudget`, `ticks_in` |
| [pipeline.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/pipeline.h) | `Pipeline`, `Every`, `SystemTimes` |
| [fingerprint.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/fingerprint.h), [snapshot.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/snapshot.h), [exact_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/exact_text.h), [state_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/state_text.h), [state.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/state.cpp) | `Fingerprint`, `first_difference`, numbers as exact text, `StateWriter` and `StateReader` with each mechanism's `store_state()` and `restore_state()`, the `Snapshot` concept and its header line, `FingerprintHook`, `write_fault` ([troubleshooting](Work-workbench#fingerprints-and-snapshots)) |
| [diagnostic_record.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/diagnostic_record.h) | `DiagnosticRecord`, `RefillDiagnostics` |
| [state_machine.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/state_machine.h), [events.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/events.h), [contacts.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/contacts.h), [log.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/log.h) | `StateMachine`, `EventLog`, `ContactTracker`, `Log` with its sinks (the run log, [troubleshooting](Work-workbench)) |
| [random.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/random.h) | Uniform and standard normal values from the raw bits of a caller's seeded `std::mt19937`; the normal values take their logarithm from `detail/portable_math.h`, a natural logarithm and exponential in double from the basic operations alone |

Each `.cpp` here implements the header of its name (`priority_steering.cpp` the box part of `steering.h`, `avoidance_guarantee.cpp` the hard constraints of `avoidance.h` behind the internal `detail/avoidance_guarantee.h`). The contract pages hold units, preconditions, errors and the behavior in depth: [math and physics](Engine-math-physics) for geometry, bodies and their queries, [navigation](Engine-navigation) for planning, steering and coordination, and [sessions and timing](Engine-runtime#sessions-and-timing) for the clocks.

## How it works

**Physics step.** Each of `World::step`'s two substeps moves all bodies along one shared timeline: find the earliest approaching contact among swept pairs, advance everyone to it, resolve the pair, repeat; correction passes then push remaining overlaps apart ([update flow](Engine-math-physics#physics-update-flow)). *Why a shared timeline:* resolving pairs at their own impact times lets a third body pass through a pair not yet resolved. The cost is an event budget: past `8 * moving bodies` events the rest of the travel is dropped (`sweep_budget_exhausted()`), favoring containment over exact distance. Fixed bodies keep their own index, rebuilt only when one changes; a sleeper counts as fixed for the step, so the same sleepers keep that index ([sleep](Engine-math-physics#sleeping-bodies)).

**Path planning.** `Navigation::rebuild` caches per grid point whether the clearance circle fits, which neighbors a swept segment reaches and its connected region; `path` runs A* over those links and string-pulls the result against the real geometry. *Why cache:* once per terrain change keeps a crowd planning in one frame cheap, and region labels let an occupied goal snap to the nearest reachable point. Lengths inside the planner are grid steps, so a caller plans in its own unit.

**Steering and avoidance.** Planning gives waypoints; steering turns them into an acceleration each step:

| Mechanism | Bodies, time | Use when |
| --- | --- | --- |
| `steer` | Any, seconds | General agents following `route_target`: arrival and predictive avoidance |
| `priority_steer` | Axis-aligned boxes and walls, caller units | Rectangular movers on a grid (i4sim) |
| `avoid_collisions` | Circles and rectangles of fixed orientation, caller units; polygons too with the guarantee | Crowds that share avoidance reciprocally; with `AvoidanceGuarantee::hard`, crowds that must never come within the clearance |
| `reciprocal_steer` | As `avoid_collisions` | `steer`'s arrival as the preferred velocity of `avoid_collisions` (Demo) |
| `tangent_steer` | Any, caller units | Experiments only; no collision-free guarantee |
| `flock_forces`, `contain` | Points with velocities, any units | Flocks: Reynolds' rules over the mates a caller found, kept inside a box (Lab's Evo) |

**Integration and time constants.** A caller integrates its agents by semi-implicit Euler: the velocity from the acceleration (`integrate_velocity`), then the position from the new velocity (`advance`), every agent's acceleration taken from one snapshot. Steering and avoidance close a gap with a time constant, `Steering::response_time` and `AvoidanceSettings::overlap_horizon`, by asking for the gap over `relaxation_time()`: the time constant itself (`Relaxation::linear`) or its exact relaxation over the update (`Relaxation::exact`). *Why exact:* linear closes the whole gap in one update once the step is as long as the time constant, so results at that step depart from what finer steps give; exact closes what the continuous model closes, at every step, so a caller keeps its step and still converges ([scheme](Engine-math-physics#integration-scheme)).

**`steer`'s two avoidances and the guarantee.** `SteerAvoidance::escape` and `bounded_escape` are explained under [seek and avoid steering](Engine-navigation#seek-and-avoid-steering), and `AvoidanceGuarantee::hard` under [guaranteed avoidance](Engine-navigation#guaranteed-avoidance).

For Lab's force arrows, `steer_forces` and `reciprocal_steer_forces` return the parts beside the same result bit for bit, `priority_steer` returns its parts always (`overlap_recovery` is the overlap force alone), and `first_contact` names the neighbor ORCA answers ([contract](Engine-navigation#time-constant-and-parts)). A caller that draws nothing pays nothing more.

**Geometry, box moves and a broad phase of one's own** are on the math and physics page: [distance, penetration and time of impact](Engine-math-physics#distance-penetration-and-time-of-impact) (GJK, EPA, conservative advancement), [box moves](Engine-math-physics#box-moves) (`clear_box_move`, `box_pair_time_of_impact`) and the [broad phase outside World](Engine-math-physics#broad-phase-outside-world) (`BoundsCache`, `OverlapSweep`, `WideQuery`, `SweptNeighbors`).

### Routes of a box among boxes

`WeightedGrid::path()` knows only blocked cells; `box_route.h` adds the boxes that stand on the grid, such as other bodies. Positions and sizes are in the grid's world units, with the grid's corner at (0, 0), and a footprint is the box's half extents, as `WeightedGrid::clear()` takes it. A box touching a blocked cell or another box counts as clear. The functions hold no state: they are as thread-safe as the grid and the bodies they read.

- `fitting_point(grid, target, half_extents)` gives the point nearest to `target` inside the target's own cell where the box stands clear. Per axis it tries the target's coordinate and the target moved half the box in from the cell's sides; on an axis where the box is wider than the cell it takes the cell's center instead, since such a box fits only where the neighbors leave room, and best centered. Of the four points those make, the nearest clear one that stays in the target's cell wins, ties in the order (target x, target y), (target x, inner y), (inner x, target y), (inner x, inner y). So a box in the way on one side moves along one axis only, and a target where the box fits comes back with its bits.
- `shortest_clear_path(nodes, clear)` is Dijkstra over the dense graph of the nodes, by Euclidean length, from `nodes[0]` to `nodes[1]`, along edges the caller's `clear(from, to)` accepts. It returns the nodes after `nodes[0]`, ending at `nodes[1]`. It asks `clear` only about an edge that would shorten the best path known to its end, and never about an edge back into the start, since the edge test is the costly part. *Why a linear scan, not a heap:* every node neighbors every other, so the scan for the nearest unvisited node costs no more, and the cost is up to n² distances and edge tests, which is why the caller bounds n.
- `route_around_boxes(grid, start, route, obstacles, options)` takes the waypoints of `WeightedGrid::path()` after `start`. An edge is clear when `grid.clear(a, b, half_extents)` holds and the box swept from `a` to `b`, grown by `clearance`, overlaps no obstacle (`swept_box_overlaps`). When every leg of `route` is clear, `route` comes back as it is, an empty one too. Otherwise the result is `shortest_clear_path` from `start` to the last waypoint over `start`, the waypoints and the clear corners of each obstacle near the route.

A corner lies `half_extents + obstacle half extents + corner_margin` from the obstacle's center on each axis; an obstacle is near when its center lies closer to a leg than the length of that sum plus the larger side of a cell. *Why corners:* a box passes tight beside another where a cell center or a circle around the box would not fit, and the waypoints keep the route's way through the grid. `BoxRouteOptions` holds `half_extents` (against the grid), `clearance` (added against each obstacle only), `corner_margin` and `max_nodes` (256), which counts the corners and not the waypoints; i4sim's tuning is 2 mm, 3 mm and 256.

**Throws and edge cases**

- `fitting_point`: `std::nullopt` for a nonfinite target, a target outside the grid, a blocked cell, or when none of the four points fits; `std::invalid_argument` for nonfinite or negative half extents. A clamped coordinate that rounds onto the next cell's edge is rejected, so the point stays in the cell asked about.
- `shortest_clear_path`: empty for fewer than two nodes or no path; of two paths of equal length the one found first is kept, lengths summed in float in the order of the path. `std::invalid_argument` for a nonfinite node, before `clear` is called; an exception of `clear` propagates, and `clear` must not change the nodes.
- `route_around_boxes`: empty when no clear path exists or when an obstacle's corners bring the nodes above `max_nodes`. `std::invalid_argument` for a nonfinite start or waypoint and for nonfinite or negative `half_extents`, `clearance` or `corner_margin`. Of an obstacle only the position and half extents are read: each must be finite, with nonnegative half extents, and no pointer null.

### Planning in space and time

Times are seconds on the caller's clock, as `double` so a long run keeps its precision; lengths are the caller's world units. Nothing here reads a clock or a `World`: the caller says what is reserved, plans, and reserves the plan.

A `Roadmap` holds positions and the straight moves between them. Nodes are numbered from zero in the order added; an edge joins two nodes both ways, joining them again changes nothing, and `neighbors(node)` is ascending. The roadmap does not decide which moves are clear: the caller adds only edges its movers can take. `grid_roadmap` makes one for a footprint on a `WeightedGrid`: a node at every cell center where the footprint stands clear, row-major by cell id, then one per given place in order (parking places, goals, holding places). Cell nodes join their eight neighbors and each place the cells of the 3 × 3 block around its own, wherever the footprint's straight move is clear; so a diagonal past a blocked side cell is no edge, and a place no clear move reaches is a node without edges, which a caller finds by its empty `neighbors()`. Grid weights play no part.

With a positive sight range the roadmap is any-angle, as Theta* routes are: every two nodes within the range whose straight move is clear are joined too, so SIPP plans straight routes across open floor. A footprint grown by a clearance keeps that clearance along every edge. *Why a range:* it bounds each node's edges, and the work, to the nodes near it, since each node looks only at the cells a range away; the edges are the same whatever the order they are found in.

A `ReservationTable` holds what movers that do not turn have reserved. A `TrajectorySegment` is a reference position moving at constant velocity from `from` at `start` to `to` at `end`, both ends included, or standing when the two points are equal; a standing segment may last forever (`end` infinite), as a parked mover does. A `PlanningShape` is a `ConvexShape` around the reference position (a box is its four corners about its center), at most 64 core points so the swept shape fits `ConvexShape::capacity`, grown by a `margin` in world units (a braking distance). `ReservationSettings` holds the `clearance` between any two shapes on top of their margins, the `time_tolerance` (0.001 s by default) and the `GeometrySettings` of the distance queries, whose touching distance a planned motion also keeps clear of the reservations, against rounding.

Two segments conflict when the shapes come closer than the clearance plus both margins at a time both cover: GJK's `distance` between one shape swept along their relative motion and the other, after a broad phase over the swept bounds (a `SpatialGrid` with cells as large as the largest bounds, so each lies in at most four cells, rebuilt on every change, for a query; an `OverlapSweep` for every pair in `conflicts()`). A query area of more than 50,000 cells scans every reservation instead, with the same result.

`safe_intervals(shape, position)` gives the closed intervals in which the shape standing there conflicts with nothing: ascending and apart, from negative infinity and to positive infinity where nothing is reserved then. `blocked_departures(shape, from, to, duration)` gives the departure times at which a move along an edge conflicts: open intervals, so their ends are safe departures. Both widen every blocked time by up to the time tolerance; a smaller tolerance costs a few more distance queries per conflicting pair. *Why one interval per reservation:* both positions are affine in the departure and the time, so the least distance over their common time is convex in the departure; a golden-section search finds its least value and bisections its crossings of the gap, raised by how fast the distance can change over the time tolerance, so a conflict shorter than the tolerance is not missed and every reported end is a safe departure.

`plan_route` is SIPP (safe-interval path planning, Phillips and Likhachev): A* over states of a node and one of its safe intervals, with arrival time as the cost and the straight-line time to the goal as the heuristic, taking every edge at the earliest departure its blocked departures and the next node's intervals allow. The mover waits at nodes at no cost, so the earliest arrival in an interval dominates every later one, and the route is optimal up to the time tolerance. The goal counts only in an interval without end, where the mover can stay.

A `RouteRequest` holds the start and goal nodes, the `start_time`, the `speed` along every edge in world units per second, the shape and `max_expansions` (100,000). The `PlannedRoute` holds the waits and moves from the start time to `arrival`, each starting where and when the one before ends, and the nodes passed. Ties go to the lower estimate, then the smaller node, then the earlier interval, then the earlier state found. A node's safe intervals and an edge's blocked departures are computed when the search first needs them.

*Why a planner per mover:* a prioritized planner plans its movers in order, each against the reservations of those before, and reserves the result, with a standing segment at the goal from `arrival` (to infinity, say) for a mover that stays; the table, the priorities and when to replan are the caller's ([planning design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-planning-assignment#reservations-in-space-and-time)). `reserve` adds to the owner's earlier reservations, and `reservations()` lists all in the order reserved; `conflicts()` gives the pairs of different owners that conflict, `first < second`, ascending by `first` and then `second`. `reserve` does not test a plan against the others: plan with `plan_route` first, or test with `conflicts()`. The mover's own reservations count like any other, so release them before it replans.

**Throws and edge cases**

- `Roadmap`: `add_node` throws `std::invalid_argument` for a nonfinite position; `add_edge` for a node at or past `node_count()` and for `a == b`, before changing anything. `position` and `neighbors` throw `std::out_of_range` past `node_count()`.
- `grid_roadmap`: `std::invalid_argument` for negative or nonfinite half extents, a nonfinite place and a negative or nonfinite sight range; a sight range of zero, the default, keeps only the neighbor moves.
- `validate(PlanningShape)`: a shape `ConvexShape` rejects, more than 64 core points, or a negative or nonfinite margin. `validate(TrajectorySegment)`: nonfinite points, a nonfinite start, an end before the start, or an infinite end on a moving segment. `validate(ReservationSettings)`: a negative or nonfinite clearance, a time tolerance that is not finite and positive, invalid geometry settings. All throw `std::invalid_argument`.
- `ReservationTable`: the constructor validates its settings; `reserve` validates the shape and every segment before changing anything; `shape(index)` throws `std::out_of_range`; `release` keeps the other reservations in their order. `position_at` clamps the time to the segment.
- `blocked_departures`: the duration must be finite and nonnegative, and positive unless `from == to`.
- `plan_route` returns `std::nullopt` when the mover is not safe at the start at `start_time`, when no route exists, and after `max_expansions` states. It throws `std::invalid_argument` for a node out of range, a speed that is not finite and positive, a nonfinite start time and an invalid shape.
- Threads: the queries are const and may run concurrently; `reserve`, `release` and `clear` run alone.

### Cycles of waits

`strongly_connected_components` finds the groups of a directed graph in which every vertex reaches every other, in one iterative Tarjan pass, linear in vertices and edges; an explicit stack replaces the recursion, so a path of a million vertices needs no call stack. A vertex on no cycle is a component of its own. Components are numbered in reverse topological order: an edge from component `a` into another component `b` has `b < a`, so the components no edge leaves come first. `component_of` gives each vertex's component; `members(c)` the vertices of component `c`, ascending, from `vertices` between `offsets[c]` and `offsets[c + 1]`.

`WaitForGraph` holds who waits for whom: an edge from a waiter to each agent it waits for, rebuilt as often as the caller likes with `reset`. It holds no time and no positions. Its `cycles()` are the components of more than one agent, the agents that block each other until one stops waiting: a deadlock, found in the tick it closes. Members are ascending and groups ordered by their smallest member; empty when nothing deadlocks. `holders(waiter)` is ascending and without repeats, `waits()` the waits in the order added, repeats included. What counts as waiting is the caller's rule, and so is breaking a cycle: Kinetra only finds it, and the caller makes one member stop waiting, by replanning it (`plan_route` after `release`) or backing it off, so the cycle is gone from the next tick's graph.

*Why a result by the edge set alone:* the adjacency is built by two counting sorts, so each row's targets are ascending and the numbering does not follow the order in which a caller happened to find its waits; self-loops and repeated edges change nothing, and a run's deadlocks are the same on every platform ([planning design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-planning-assignment#deadlocks-as-cycles-of-a-wait-for-graph)).

**Throws and edge cases**

- `strongly_connected_components` throws `std::invalid_argument` for an edge with an endpoint at or past the vertex count; `members` throws `std::out_of_range` at or past `count()`.
- `WaitForGraph::add_wait` throws `std::invalid_argument`, before changing anything, for an agent at or past `agents()` and for an agent that waits for itself; a wait added again changes no result. `holders` throws the same for an agent out of range.
- A `WaitForGraph` is not thread-safe; a copy is independent.

### Assignment

`min_cost_assignment(rows, columns, costs)` pairs the rows of a cost matrix with its columns, such as free movers with open tasks, at the least total cost, by the Hungarian method with potentials (Kuhn-Munkres, shortest augmenting paths) in O(min² · max). `costs` is row-major, `costs[r * columns + c]`, each a finite value in any unit, negative allowed, or `excluded_pair` for a pair never assigned, such as a mover without a route to a task. Rows and columns may differ in number; a matrix with more rows than columns is solved transposed.

The result assigns as many pairs as the allowed ones permit, and among those the least total cost. `column_of_row` and `row_of_column` are each other's inverse, with `Assignment::none` for a row or column left over; `pairs` counts the pairs and `cost` sums their costs in row order. *Why a cost pair inside:* the method orders costs as (excluded pairs, cost), so it keeps as many pairs as the allowed ones permit before it minimizes their cost, where a large finite stand-in would swallow real costs or be beaten by them.

*Why the same everywhere:* the method does only additions, subtractions and comparisons in a fixed order, and among equal candidates the lowest column wins at each step, so the same matrix gives the same assignment on every platform ([planning design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-planning-assignment#work-and-parking-as-assignments)). Which of several tied optima that is, is not otherwise promised; an all-equal matrix gives row `i` column `i`.

**Throws and edge cases**

- `std::invalid_argument` when `costs.size()` is not `rows * columns`, or a cost is NaN or negative infinity.
- Where sums of costs round, the total may differ from the exact optimum by that rounding; costs whose sums stay exact, such as integers, give the exact optimum. Sums of up to `rows + columns` costs must stay finite.

### Game search

Kinetra has two searches over one description of a game. **`AlphaBetaSearch`** is exact to the depth it completes: its value is that of plain minimax to that depth, and when no line reached the horizon it is the game's own value (`solved`). **`MonteCarloSearch`** promises no value: it samples, and with enough iterations its most visited move tends to the minimax move. An application uses alpha-beta where the game is narrow enough to look deep within its budget, as Dotio's pursuers do, and Monte Carlo where the tree is too wide for that. Both count work, never time, break ties by the game's move order, and give the same result on every platform.

A game is a `SearchGame`: positions (`State`) and moves (`Move`) as copyable values, and const members:

- `maximizing(state)`: whether the side to move maximizes. Sides need not alternate.
- `moves(state, out)`: appends the legal moves to an empty `out`, in the game's fixed order, likely best first: the search then prunes more, and among moves of equal value the earliest wins. Called only for a state without a terminal value, which must have a move.
- `apply(state, move)`, `terminal_value(state)` (a value, or nothing while the game goes on) and `evaluate(state)` at the horizon.
- `hash(state)`: a 64-bit key. Positions with the same key count as one, so it must tell apart every two positions whose values or moves differ, the side to move included.

All of them must be deterministic and depend only on their arguments. A position's value must not depend on the path to it, so a game that rewards an early end keeps the move count in its state and its hash. A `DepthCostGame` adds `depth_cost(state, move)`, the steps of depth a move takes, such as 1 for the move that closes a round and 0 for the others, so deepening goes by whole rounds; without it each move costs 1, and every chain of moves of cost 0 must end.

Values (`GameValue`) are 64-bit integers, so the same on every platform, and lie strictly between `-game_value_limit` and `game_value_limit`, which the search uses as its infinities. `ZobristKeys` gives a game one 64-bit key per feature of a position (a piece on a cell, the side to move, a phase), so a position hashes as the exclusive or of its features' keys; they are the raw draws of `std::mt19937_64` from `zobrist_seed`, which the C++ standard fixes, and the first `n` keys do not depend on how many are drawn. A copy is independent, and reading is thread-safe.

`AlphaBetaSearch` runs each iteration one step deeper, a step being a move or what `depth_cost` counts, until `max_depth`, the node budget or a solved value; the result is the last complete iteration's value and principal variation.

```mermaid
flowchart LR
    Root["search(game, root)"] --> Iter["iteration at depth d"]
    Iter --> Visit["visit: budget, terminal, horizon"]
    Visit --> Table{"entry for<br/>(hash, d)?"}
    Table -- "value or bound decides" --> Back["return"]
    Table -- "no" --> Expand["expand: table move first,<br/>then the game's order"]
    Expand --> Visit
    Iter -- "complete" --> Keep["keep value and line;<br/>stop when solved or at max_depth"]
    Keep --> Iter
    Visit -- "budget spent" --> Last["result of the last complete depth"]
```

*Takeaway:* the budget and the table never change what an iteration returns, only how many positions it visits and how deep the result goes.

A root that has already ended returns at once: its terminal value, `solved`, depth 0, one node and no move. *Why a node budget, never a clock:* a result depends only on the game and the settings, on every machine and at every thread count; iterative deepening still gives a result at any budget, and the first depth always completes so there is always a move. *Why ties by the game's order:* a move earlier in the order than the best so far is searched with the window widened by one toward the best value, which with integer values tells "equal" from "worse", so at every position inside the window the chosen move is the first best in the game's order, as plain minimax that keeps its first best move chooses.

*Why the table is keyed by position and depth:* a value counts only at its own depth, so every iteration equals plain minimax to its depth, and a position met at two depths keeps both entries, so the line through a transposition can be followed in the table; an entry one step shallower, from the previous iteration, still orders the moves. The table always replaces, since the newest result is the one the search most likely meets again, and is cleared per search by a generation count, in constant time; when the count wraps around, the old entries are erased for real. The [game theory design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-game-theory-tuning#the-search) says how Dotio's pursuers use it.

`AlphaBetaSettings`: `max_depth` (64, at least 1), `node_budget` (20,000 positions over all iterations) and `table_bits` (16, at most 24: 2^bits entries). `AlphaBetaResult`: `value`, `principal_variation` (the best move, then the best reply, and so on, ties to the earliest move), `depth` completed, `solved`, and `nodes` visited, the abandoned iteration included. Keep one `AlphaBetaSearch` for many searches of a game type: its table is allocated once, where the free `alpha_beta_search` allocates one per call; `monte_carlo_search` is the same for the tree's storage.

`MonteCarloSearch` (UCT) searches the same `SearchGame`. Each iteration walks from the root through positions whose moves have all been tried, taking the child with the highest UCT score for the side to move there (its mean reward, or one minus it for the minimizer, plus `exploration` √(ln N / n)); at the first position with an untried move it tries the next one in the game's order, plays out from the new position for `playout_depth` steps of depth, or to the game's end and its terminal value, and adds the reward, in [0, 1] from the maximizer's view, to every position on the path. A position that has ended adds its terminal reward and is not expanded. It plays the most visited root move and reports every root move's visits and mean reward, so a caller can add noise before it chooses.

```mermaid
flowchart LR
    Root["search(game, root, random)"] --> Select["select: highest UCT score<br/>while every move is tried"]
    Select --> Expand["expand: the next untried<br/>move in the game's order"]
    Expand --> Playout["playout: playout_move or<br/>uniform_index, then evaluate"]
    Playout --> Backup["back up the reward<br/>along the path"]
    Backup -- "iterations left" --> Select
    Backup -- "budget spent" --> Result["most visited root move,<br/>ties to the earliest"]
```

*Takeaway:* the result depends only on the game, the settings and the state of the caller's generator, and with enough iterations the most visited move is the minimax move.

*Why the caller's generator:* the simulation keeps no random state of its own; a caller seeds a stream for the search from its seed and a tag, as Lab does for wander and behavior, so the search shifts no other feature's draws. A playout draws exactly one `uniform_index()` per move, never a standard distribution, and a game with `playout_move` (`PlayoutGame`, a deterministic choice such as a greedy step) draws nothing, so with one seed the result and the generator's state afterwards are the same everywhere; rewards are summed in iteration order. *Why its own logarithm:* `std::log` may differ in the last bit between C libraries, which could tip a comparison of two scores; `visit_log` uses only IEEE arithmetic in a fixed order (exactly 0 for 1, within a few units in the last place otherwise), and the score adds `std::sqrt`, which IEEE rounds alike.

*Why the next move in the game's order, not a random one:* ties of scores and of visits go to the earliest move, as in alpha-beta, so every choice the tree makes is fixed by the game. Values map to rewards linearly between `reward_low` and `reward_high`, clamped beyond them, or by the game's own `reward` (`RewardGame`), non-decreasing in the value. There is no transposition table: `hash` is not used.

`MonteCarloSettings`: `iterations` (5,000, at least 1), `playout_depth` (0: a new position is evaluated where it stands), `exploration` (√2, the constant of UCB1 for rewards in [0, 1]; finite, not negative), `reward_low` and `reward_high` (−1 and 1). `MonteCarloResult`: `root_moves` (every legal root move in the game's order, with its visits and mean reward, 0 for an untried one), `best`, `principal_variation` (the most visited line, as far as the tree reaches), the mean `reward` at the root, `iterations` spent and `nodes` (at most one more than the iterations). For a root that has ended these are empty or 0, and `reward` is its terminal reward.

**Throws and edge cases**

- `ZobristKeys::operator[]` throws `std::out_of_range` at or past `size()`.
- `AlphaBetaSearch` throws `std::invalid_argument` for `max_depth` 0 or `table_bits` above 24, and from `search()` for a position without a terminal value that has no moves, a position with more than 2^32 − 1 moves, and a value outside `game_value_limit`.
- The principal variation of alpha-beta runs to the horizon or the game's end, except where the table gave a position's value and the entry for the rest of the line was replaced since: there it stops early.
- `MonteCarloSearch` throws `std::invalid_argument` for 0 iterations, an exploration that is negative or not finite, `reward_low` not below `reward_high` or either outside `game_value_limit`; and from `search()` for a position without a terminal value that has no moves, a value outside `game_value_limit`, a `playout_move` index out of range, a playout position of more than 2^24 moves where the search draws the move (the reach of `uniform_index()`) and a reward outside [0, 1].
- In both, exceptions from the game pass through, `game` is only read during the call, a copy is independent, and neither is thread-safe: use one object per thread.

### Pursuit game and retrograde analysis

`PursuitGame` is the game Dotio's pursuers search, on any undirected graph: one evader and one to four (`pursuit_max_pursuers`) pursuers, one vertex each. In a round the evader moves once, then each pursuer in turn as often as its speed gives it; a move goes to a linked vertex or stays, the move to its own vertex. A speed is in quarters of the evader's, 1 to 16 (`pursuit_max_speed`): 4 (`pursuit_equal_speed`) moves once a round, 5 five times in four rounds, 2 once in two, spread evenly over the rounds (⌊(r + 1)q/4⌋ − ⌊rq/4⌋ moves in round r, as Bresenham spreads steps). The moves of the rounds until the pattern repeats, 4 / gcd(4, speeds) rounds and so at most four, form a cycle of `cycle_length()` steps, and a state's `step` is its place in it, so who moves and the round's phase are part of the position.

A `PursuitState` holds the evader's vertex, the pursuers' vertices in the order of the rules' speeds (slots past the pursuer count are 0), the `step` and the `moves` played by both sides. `start(evader, pursuers)` gives the state at the start of a round, the evader to move, after no moves. The game's members do not check a state: it must come from `start`, `apply` or `state_at`. Links join both ways; self-links and repeated links change nothing, so every result depends only on the set of links.

**Value.** The pursuers minimize and the evader maximizes. The game ends when the caller's capture test (`PursuitCapture`, deterministic, such as a sight test between two cells; empty means standing on the evader's vertex) holds for a pursuer, worth −(C − p) after p moves, with C the rules' `capture_value` (2^32 by default; above zero, below `game_value_limit`, and above the longest line searched, since a capture after C moves or more is worth −1).

A position that goes on is worth w_t × territory + w_e × exits + w_d × distance (`PursuitEvaluation`, 4, 16 and 1 by default). The territory is the vertices the evader reaches strictly before every pursuer, its own included, by breadth-first distance in rounds, each side at its speed: d_e against d_i / (q_i / 4), compared in integers as d_e × q_i < 4 × d_i. The exits are the caller's (a window's border cells, say) in that territory, and the distance sums the pursuers' distances to the evader in moves, each capped at `distance_cap` (8), unreachable ones too. `evaluation()` gives these parts for any state, captured or not. *Why territory and exits:* a pursuer lowers them by closing an exit or a loop, which a short search cannot see otherwise.

**Search.** The move that closes a round costs one step of depth, so iterative deepening goes by whole rounds. Moves come in the order the search tries them: a pursuer's nearest to the evader first, the evader's farthest from its nearest pursuer first, ties by ascending vertex. A game of at most `pursuit_table_vertices` (1,024) vertices builds every pair's distance once, a breadth-first search per vertex at construction, two bytes per pair and 2 MiB at most, and `with_rules()` gives the same graph under other pursuers or weights without building it again. Evaluating with the distances alone then costs a lookup per pursuer, `evaluation()` a pass over the vertices per piece, and ordering a piece's moves a lookup per move and piece; a larger graph runs a breadth-first search per piece instead. The values, moves and order are the same either way. Copies are independent, and const members are thread-safe if the capture test is.

`retrograde_analysis` solves a finite game between an attacker, who wants to reach a won state, and a defender, who wants to avoid it forever: here the pursuers and the evader. A `RetrogradeGame` numbers its states `0 .. state_count() - 1` and has const members `attacker_won(state)`, `attacker_to_move(state)` (sides need not alternate), `successors(state, out)` (called only for a state not won, which must have one) and `predecessors(state, out)`; repeats count once, won states listed among predecessors are ignored, and the two relations must be each other's inverse, which the analysis cannot check. It starts from the won states and works backwards in layers, an attacker's state won in d + 1 moves once one successor is won in d, a defender's once the last successor is, counted down per state.

```mermaid
flowchart LR
    Won["won states:<br/>value 0"] --> Queue["queue in order of value"]
    Queue --> Pred["predecessors of a state<br/>of value d"]
    Pred -- "attacker to move,<br/>unresolved" --> Set["value d + 1, queued"]
    Pred -- "defender to move" --> Count["count down its<br/>unresolved successors"]
    Count -- "reaches 0" --> Set
    Set --> Queue
    Queue -- "empty" --> Never["the rest: retrograde_never"]
```

*Takeaway:* every state is queued at most once and in order of its value, so the first successor that resolves an attacker's state is its best and the last that resolves a defender's state is its longest delay.

The result has two bytes per state: the number of moves, by both sides, to a won state when the attacker wins as soon as it can and the defender delays as long as it can; 0 in a won state, and `retrograde_never` (65,535) where the defender avoids every won state forever. The time is linear in the states and their moves. Beside the result it uses two bytes per state for the defender's counts and four per resolved state for the queue. For the pursuit game, `index()` numbers every placement of the pieces, pursuers unsorted, at every step: `state_count()` is `cycle_length() × vertex_count()^(pursuers + 1)`, step fastest in the mixed radix, then the evader, then the pursuers in order, and the move count is not part of a numbered state.

*Why capture values fall with the move count:* the pursuers prefer a sooner capture and the evader a later one, so full-depth alpha-beta's value is −(C − d) with d the table's value; the move count is in the state and its hash, as `SearchGame` asks of a game that rewards an early end. *Why weights are not negative:* an evaluation is then at least zero and every capture below it, so the evader never prefers a capture to a position that goes on. *Why the hash sorts pursuers of equal speed only where the evader moves:* there they are interchangeable; within a round, one may have moved and the other not.

*Why numbered states keep the pursuers unsorted:* the index is a plain mixed radix, and predecessors are the mover's linked vertices, since links join both ways. On a 16 × 16 arena of 158 free cells with eight neighbors, two pursuers give 11.8 million states, solved in 1.7 s with `-O2` at about eight bytes per state during the solve, twice what sorting would give but within the design's means. The [game theory design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-game-theory-tuning#the-exact-capture-value) says how Dotio measures its pursuers against the table.

**Throws and edge cases**

- The `PursuitGame` constructor throws `std::invalid_argument` for no vertices, a link or exit at or past the vertex count, a pursuer count or speed out of range, a negative weight, a capture value out of range, and weights and distance cap that could carry an evaluation past `game_value_limit`. `with_rules` throws the same for rules out of range.
- `neighbors` (ascending, without the vertex itself) and `exit` throw `std::invalid_argument` for a vertex out of range; `mover` (0 for the evader, `i + 1` for pursuer `i`) and `closes_round` for a step at or past `cycle_length()`; `start` for a vertex out of range or a pursuer count other than `pursuer_count()`; `apply` for a move that is not to the mover's vertex or a linked one.
- `state_count` throws `std::overflow_error` when the count does not fit in `std::size_t`; `index` and `state_at` throw that too, and `std::invalid_argument` for a vertex, step or index out of range. `state_at` gives the state after no moves.
- `retrograde_analysis` throws `std::invalid_argument` for more than 2^32 − 1 states, a state out of range among successors or predecessors, a state not won without successors, and a state with more than 65,535 distinct successors; `std::overflow_error` for a value of 65,535 moves or more. Exceptions from the game pass through.

### A body with a heading

`step_heading_body` moves a `HeadingBody` (velocity, unit heading, angular velocity) one step, for movers that point somewhere and cannot turn at once, such as Evo's creatures under `--movement body`. The command is a thrust along the heading and an asked angular velocity; the limits are plain numbers (forward and side drag, a turn time and a turn rate), and what sets them belongs to the application. First the angular velocity follows the asked turn, clamped to the rate, as an implicit first-order lag, `w' = (T w + dt a) / (T + dt)`, so it never overshoots at any step; then the heading turns as `normalized(h + perpendicular(h) w' dt)`; then the velocity, split along and across the new heading, steps implicitly per part, `v' = (v + a dt) / (1 + k dt)`.

A side drag above the forward one is a keel: the body slips less in a turn and carves a circle of radius speed over rate. *Why implicit steps:* they are stable at any step, end at the top speed `thrust / forward_drag` without a clip, and only shrink a part without thrust, where an exact decay would need an exponential. *Why no angle:* a square root turns the heading where an angle would need a sine and a cosine, so only `+ - * /` and `sqrt` enter and the result is the same float on every compiler and C library. In floats, a part that approaches the top speed stops within `1 + 1 / (k dt)` float steps of it, where a step's change falls under half a float step; any form of the step does.

The function is out of line, so Kinetra's own flags compile it (no fast-math, no fused multiply-add on the CI targets). Units are the caller's, one length and one time unit throughout: velocity in length per time unit, angular velocity in radians per time unit, positive counterclockwise. The heading is a unit vector up to rounding, renormalized at every turn; the velocity need not point along it, so the body slips. An infinite turn asks for the full rate that way. A `dt` of zero returns the body unchanged; a negative or nonfinite `dt`, a nonfinite velocity or angular velocity, a zero or nonfinite heading, a nonfinite thrust, a NaN turn and negative or nonfinite limits throw `std::invalid_argument`.

Edge cases of the limits and the command:

- A zero forward drag has no top speed.
- A `turn_time` of zero follows the asked turn at once.
- Both drags and the turn time must be nonnegative, and the turn rate finite and nonnegative.
- A negative thrust pushes backward. Not `Body`: that is a collision body with a scalar angle, a shape and isotropic damping in `integrate()`, which would need a sine and cosine per step and carries what a mover of this kind does not use ([plan](https://github.com/SMB-M87/Kinetra-Lab/pull/677)).

### Points near each other

`PointIndex` indexes points by square cells: a query returns the indices of the points in a box, edges included, ascending and unique, as `SpatialGrid` would for boxes of zero size, but each point lies in one cell, so no result needs a test against a box met in an earlier cell. `pairs_within(reach)` lists every pair at most `reach` apart along both axes, each once, and `neighbors_within(reach)` lists each point's neighbors ascending, in one pass over the occupied cells instead of a query per point.

The reach must lie below 0.99 of the cell, so two points within it lie in one cell or in two next to each other after the rounding of their cells. The cells cover the points' bounds, at most 16 per point (1,024 for few points): a wider spread takes larger cells, a quarter larger at a time, which changes how many points a query tests, never which it returns. There is no incremental update: rebuild whenever the points move; a rejected rebuild keeps the previous index. A query sorts its result in storage the index keeps, so two threads may not query one index at once.

`proximity_clusters(points, reach)` gives the connected components of the graph that joins every two points at most `reach` apart (Euclidean, the reach included), for a camera or a map that finds each group of a crowd that has spread out. It filters the index's close pairs by the Euclidean reach in double, since a float square overflows long before the reach limit of 10^37, and joins them by union-find by size with path compression. Clusters come largest first, ties by their lowest point, and each carries its count, its center (summed in double, so a crowd far from the origin keeps it), its bounds and that lowest point, which names it; `labels` gives each point's cluster.

The result is the same under a translation, and under a scale of points and reach together, wherever the floats compare the same. A reach below 10^-30 acts as zero, joining only points on top of each other. It costs about O(n + p) beyond the index's rebuild for p pairs within the reach along both axes, and holds those pairs at once: a crowd packed tight against the reach has nearly n²/2, so call it on such a crowd rarely, not every frame.

Throws and edge cases:

- `PointIndex(cell)` and `set_cell()` throw unless the cell is finite and positive. `rebuild()` throws for a nonfinite point or more points than a `std::uint32_t` counts, and keeps the previous index then.
- `query()` clears `found` first, and throws for a nonfinite or inverted area, leaving `found` unchanged. A query outside the cells looks in the nearest one.
- `pairs_within()` and `neighbors_within()` throw for a negative reach or one not below 0.99 of the cell. Pairs come as (lower, higher) in no fixed order; each point's neighbors come ascending.
- `proximity_clusters()` throws for a negative or nonfinite reach, one above 10^37, a nonfinite point, or `std::uint32_t`'s largest value of points or more. A point alone is a cluster of one; points on top of each other always share one.

### A field of values and an exact spread

`CellGrid<T>` holds one value per square cell over a box, row by row, for a layer such as Evo's plants, where every cell has an amount and amounts move between neighbors. It reuses `GridCell`, `grid_cell()` and `grid_cell_center()`: the cells cover the box with whole cells, a point on the border between two cells belongs to the cell after it, a point on the box's maximum edge to the last row or column, and a point outside the box has no cell. Cell (0, 0) has its corner at the box's minimum, rows count along +Y and columns along +X, and cell (row, column) has the index `row * columns() + column`. There are `ceil(width / cell_size)` columns and `ceil(height / cell_size)` rows, at least one each, so the last row and column may reach past the box.

A grid holds at most 2^24 cells, so a bad box or cell size throws at once instead of allocating gigabytes; a nonfinite or inverted box and a cell size that is not finite and positive throw too, and a box of zero width is one column. It owns its values and copies as a value; `values()` is valid while the grid lives and is not moved from. The neighbors of a cell are those across its four edges that lie in the grid, in ascending index order. *Why a new type:* `SpatialGrid` and `PointIndex` index objects and hold no value per cell, `WeightedGrid` and `OccupancyRaster` own route costs and walls of fixed types, and `CollisionGrid` is a borrowed view.

`spread(grid, share, slice)` moves `floor(amount * share / 4)` from every cell of the slice to each neighbor inside the grid; the quarter of a missing neighbor stays. Every move subtracts from one cell what it adds to another, so the sum is kept exactly. `share` is a ratio of two 32-bit integers and the floor is computed as `(a / D) * n + (a % D) * n / D` with `D = 4 * denominator`, whose product stays below 2^64: exact on every compiler, without floats or 128-bit integers, also for `int64_t` amounts near their maximum. *Why simultaneous within a call:* every amount of the slice is read into a slice-sized scratch before anything moves, so the result does not depend on the order of the cells and nothing drifts toward a scan direction, without copying the whole grid.

*Why slices:* a caller that updates a large grid spreads one slice per tick, `grid.slice(parts, tick % parts)`, so the cost is spread evenly. Slice `part` of `parts` holds the indices from `part * size() / parts` up to `(part + 1) * size() / parts`, so the slices cover every cell once and some are empty when there are more parts than cells. A slice spread moves from the slice's cells only, while their neighbors may lie outside the slice, so `parts` successive slices are one full spread of the grid in sequence, not simultaneous; the sum holds after every slice. A `scratch` vector passed in and kept by the caller makes a spread allocate nothing once it has grown. A negative amount, an invalid share or a slice outside the grid throws before anything moves; the values must fit in `T` after the spread, which they do whenever the grid's total does.

Throws and edge cases:

- `slice(parts, part)` throws for zero parts, more than 2^32 parts or `part >= parts`. The bound keeps the arithmetic exact: 2^32 parts times at most 2^24 cells stays below 2^64.
- `index()`, `cell()`, `center()`, `neighbors()` and `at()` throw `std::out_of_range` outside the grid. `cell_of()` gives `std::nullopt` for a point outside the closed box and throws for a nonfinite one.
- A `SpreadShare` is valid for `0 <= numerator <= denominator` and `denominator > 0`.

### Chunks around a view

A world too large to hold, such as Demo's terrain, is generated in square chunks around the view, each from its coordinate alone. `ChunkCache::update(view, margin, generate)` generates the missing chunks in x-then-y order before it evicts or adds any, so a throw changes nothing and a chunk in range is never generated twice. The coordinate limit keeps chunks where floats place contents finely; the chunk maximum bounds memory when zoomed out. Chunk (x, y) covers world x from `x * chunk_size` to `(x + 1) * chunk_size`, and y alike; a point on an edge between chunks belongs to the chunk after it. `range(view, margin)` is the rectangle of chunks from the view's minimum corner to its maximum one, widened by `margin` chunks.

A view must be finite, ordered and within plus or minus the coordinate limit on both axes (`within()`), and an update whose range holds more than the chunk maximum throws before anything changes. The generator must give the same chunk for the same coordinate every time, so a chunk that is evicted and comes back is the chunk it was; the cache does not check it. Only a failed allocation while the new chunks are stored can leave some old chunks evicted and some new ones added. *Why the generator comes with each call:* the cache holds values only, so a copy is independent of its owner. A const cache may be read from several threads; updating it may not overlap anything else.

Throws and edge cases:

- The constructor throws for a chunk size or coordinate limit that is not finite and positive, a limit whose chunks lie beyond the range of int, or a chunk maximum below one.
- `chunk_of()` throws for a nonfinite point or a chunk beyond int. `range()` throws for an area that is not `within()`, a negative margin or a range beyond int; it does not bound the count, which `update()` does.
- `ChunkRange::count()` is zero when `last` lies before `first` on an axis, and the largest `std::uint64_t` for a range of every int on both axes, whose true count, 2^64, does not fit.

### Tick pipeline

How many ticks a frame runs is the clocks' part ([sessions and timing](Engine-runtime#sessions-and-timing)): after a long stall `FixedClock` runs at most its cap of ticks (16 by default) and drops the rest of the backlog, because catching up would freeze the window and its input while the simulation ran seconds of ticks in one frame; the simulation then lags wall-clock time by what was dropped.

`Pipeline<Context, Systems...>` runs the parts of a tick, held by value, in the listed order on the application's context; `Every<N, System>` runs one on every N-th call, and a hook such as `SystemTimes` times each system. *Why a template:* every lab writes its tick this way, so order, debug switches and timing read the same everywhere ([refactor program](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-refactor-program#the-pipeline)); the cost is longer compiler messages. *Rule:* `disable(i)` is a debug function, offered only in a debug menu, never in a setting, blueprint, sweep or command line, and a run's summary says when a system was off (`all_enabled()`); a result recorded with a system off is not a result of the application, and a setting that already switches a behavior stays that behavior's switch.

**Order and visibility within a tick.** `run(context)` calls each system that is on once, in the listed order; a system that is off is not called at all, so its own state, such as the phase of an `Every`, waits. The context is the application's type: the references to its simulation and the tick's input, plus what the systems tell each other during the tick. So whatever system `i` writes, later systems of the same tick read, and earlier ones only in the next tick. An event added to an `EventLog` is in `events()` at once, for the rest of the tick and until the application clears the log. A `ContactTracker`'s `started()` and `ended()` change only when the system that finds the touching pairs calls `update()`: the systems after it see this tick's changes, those before it the last tick's. A system that throws ends the run: the exception propagates and the systems after it do not run in that tick.

The pipeline holds its systems by value, so a system keeps its state from tick to tick and a copy of the pipeline runs on independently; `system<I>()` reads or sets one between ticks. `Every<N, System>` counts its own calls and runs the system on the N-th, 2N-th and so on; a throwing system still counts as run. A hook is called `before(i)` and `after(i)` around each system that runs, and `start()` once per run, before any system, when it has one; it writes nothing the simulation reads, so a run with a hook is the run without. `SystemTimes` sums the seconds of each system since its `clear()` from a `Clock` it holds by value (by default `std::chrono::steady_clock`, in a test one stepped by hand); a system that is off or threw adds nothing, and a frame of several ticks shows their sum.

Throws and edge cases:

- `enabled()`, `enable()` and `disable()` throw `std::out_of_range` for an index at or past the number of systems. `system<I>()` is checked when it compiles.
- A hook's `start()` runs once per run, even when every system is off; a system that is off is not reported to the hook.
- `Every<N, System>` needs N of at least one; `Every<1, S>` runs on every tick. `phase()` counts the calls since it last ran, in [0, N), and `ran()` is false before the first call.
- `SystemTimes::before()`, `after()` and `seconds()` throw `std::out_of_range` for an index at or past `Count`, before reading the clock or changing a sum.

### Diagnostics of a paused simulation

A tick records forces and aids only for the bodies the debug view chooses, since recording every body costs a headless run time for nothing. But a paused simulation runs no tick, so a body selected while paused would show nothing. `DiagnosticRecord` knows the choice it was filled for; when the choice changes, `RefillDiagnostics`, run once per frame after the ticks, replays the lab's steering from the tick's kept inputs without moving anything.

```mermaid
sequenceDiagram
    participant V as debug view
    participant R as DiagnosticRecord
    participant T as tick
    participant F as RefillDiagnostics (each frame)
    T->>R: begin(bodies, DiagnosticInputs::kept), then start_aids and set_forces
    Note over V,F: paused: no tick runs
    V->>R: select(other body)
    F->>R: needs_refill()? yes: restart()
    F->>F: lab's replay: steer again from the kept inputs, move nothing
    R-->>V: aids(body), forces(body)
```

*Takeaway:* refilling costs one comparison per frame until the choice changes, then gives bit for bit what the last tick would have recorded.

**The record's contract.** A choice is the forces of every body or none, and the aids of no body, of the selected one or of all (`AidedBodies`); two choices are equal when they differ only in a selection that does not count. A choice set by `record_forces()`, `record_aids()`, `select()` or `choose()` takes effect at the next fill, except that switching forces or aids off drops them at once. `begin()` drops every entry and makes an empty one per body while anything is chosen; the tick then calls `start_aids()` and `set_forces()` only for the bodies the choice names, and both throw for any other. `filled()` is the choice the entries hold, `current()` whether that is the choice now, and `needs_refill()` whether it is not and the fill was kept.

`restart()` throws `std::logic_error` when nothing was kept; `forget()` drops the entries and the kept bodies when the bodies change, as streaming does. A key is a `BodyHandle`, an index, or an application's key with a `DiagnosticSlot`: an entry is stored per slot with its key, so a stale handle whose slot another body took finds nothing, and the memory grows with the largest slot of a fill. `NoForces` serves an application that keeps its forces in its own bodies. A replay that throws leaves the record forgotten, so it shows nothing rather than part of the new choice, and the exception propagates. The record is a value type, not thread-safe, and recording changes nothing a tick computes.

Throws and edge cases:

- Under `AidedBodies::selected` an empty selection aids no body.
- `forces(body)` and `aids(body)` are null for a body that was not diagnosed or not in the last fill, while forces or aids are off, and after `forget()`.
- A custom key needs a `DiagnosticSlot` specialization that maps it to small, dense numbers, since the memory grows to the largest slot. `record_aids()`, `choose()` and `begin()` throw for a value outside their enum, before changing anything.

**When a lab keeps its inputs.** One rule for every lab:

1. **Replay by default**: record for the choice, keep what the fill read, refill.
2. **Keep always** when keeping costs under 1 % of the ticks per second of the lab's largest headless benchmark (Demo moves its tick snapshot).
3. **Keep opt-in** at 1 % or more (i4sim: 4 %): off for headless runs, sweeps and recordings; the interactive view turns it on before its first tick.
4. **Record always**, without replay, only when the diagnosing step also moves the bodies and recording all costs next to nothing (Dotio's enemies).

Recording, keeping and refilling only observe; each lab pins a run that records everything against one that records nothing. *Why in Kinetra:* Demo and i4sim wrote this bookkeeping twice and it holds no game rule ([ADR 0019](https://github.com/SMB-M87/Kinetra/wiki/2026-11-29-decision-0019-mechanisms-without-game-rules)); the replay stays in the lab.

### State machines, events and contacts

Three mechanisms every lab wrote by hand, none holding a game rule ([refactor program](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-refactor-program#decisions)).

- **`StateMachine<States...>`** holds one of the application's state types in a `std::variant`; a change builds the next afresh, and a nested `Memory` outlives visits. `change<Next>(context, args...)` builds the new state, calls the old one's `on_exit`, moves the old state's memory to the machine and the kept memory of `Next` into the new state, makes it current and calls its `on_enter`; each hook only when the state declares it, with the context passed to `change()` when it takes one. A change to the current type is a new visit with both hooks; the constructor calls none. If building `Next` or `on_exit` throws, nothing changed; if `on_enter` throws, the machine is in `Next`. A hook may not change the state (`std::logic_error`). States must move without throwing, since the machine moves them where an exception has nowhere to go.

  `memory<State>()` of a state that is not current is what its next visit starts with. A state may change the state during its own `visit`: the change takes effect at once for `is()`, `get_if()` and a nested visit, while the old object lives in a `std::list` until the outermost visit returns, so a reference into it that the visit returns dangles. Never move a machine during a visit of it; a copy is a second machine and is not being visited. A state with memory declares a nested type `Memory` and holds a public data member of that type named `memory`; the first state, from the constructor, keeps the memory it was built with. *Why a variant, not an enum:* a visit's data belongs to its state and starts afresh with it, which an enum leaves the owner to reset by hand.
- **`EventLog<Event>`** appends what happened in a tick, in order, by value. No decision reads it, so recording can stop and start without changing a run; events recorded so far stay. `add_from(make)` calls `make` only while recording, for an event that costs more to build than the tick needs. Its memory grows until `clear()`, so a long run clears it once the events are read, or records only when asked.
- **`ContactTracker`** reports which of a tick's touching pairs start and end, ascending; sorted input pays no sort. The ids are the application's (an index into its bodies, or a wall numbered after them) and must name the same thing from tick to tick for a contact to continue. A pair and its reverse are one contact, stored with `first < second`, and a pair listed twice counts once; a pair of an id with itself throws before anything changes. `clear()` forgets every contact without ending it, for a new run or when ids change meaning: the next update reports each pair as started. Its buffers are kept, so a steady number of contacts allocates nothing.

**Traffic admission.** `TrafficGate::update` takes full snapshots of who requests and who occupies a zone. Occupancy beats the queue, and a grant is never revoked: an approaching agent may no longer be able to stop.

## Invariants and contracts

- **Headless.** No source here includes SDL, OpenGL or a Lab header; the external consumer builds this target without the runtime.
- **Determinism.** No random generator or global mutable state, so equal inputs give equal outputs on one machine; `ZobristKeys` draws its keys from the raw bits of `std::mt19937_64` with a fixed seed, the same on every platform, and the game search counts positions, never time. `random.h` uses the raw bits of the caller's seeded generator, never a standard distribution, which differs between standard libraries, and `standard_normal` the portable logarithm of `detail/portable_math.h`, never `std::log`; simulation code calls `kinetra::sin`, `cos`, `exp`, `atan2` and `asin`, never the `std::` float functions, and `std::sqrt`, not `std::hypot`, so results do not depend on the C library ([limits](Engine-math-physics#limits-and-verification), [same seed, same run](#same-seed-same-run)).
- **Validation at the boundary.** Public entry points throw `std::invalid_argument` (or `std::out_of_range`) before changing state; a rejected `Navigation::rebuild` keeps the previous snapshot. A few geometric queries (`bounds`, the swept box tests, `BoundsCache::of`, `OverlapSweep::pairs`) validate nothing, as their summaries say.
- **Exact spread.** `spread()` keeps a `CellGrid`'s sum exactly and refuses a negative amount, an invalid share or a slice outside the grid before anything moves.
- **Values, not references.** `World` and `Navigation` copy the bodies they are given. `CollisionGrid` is the one borrowed view: its cell span must outlive the query.
- **Stable handles, movable indices.** A `BodyHandle` lasts until its body is removed or the world cleared. `remove` swap-removes, which changes the order `step` visits and so later results ([contract](Engine-math-physics#bodies-in-a-world-indices-and-handles)).
- **Sleep is the caller's.** The world never sleeps or wakes a body itself, and a sleeper is bit for bit unchanged by a step.
- **Steering never integrates.** The caller owns the clock and the integration step. Kinetra's one scheme is semi-implicit Euler, `integrate_velocity` then `advance`, which `integrate` and `World::step` run too ([scheme](Engine-math-physics#integration-scheme)).
- **A moving origin.** `PassingCoordinator` and `RouteFollower`, the parts that keep world points across steps, move them with `translate(offset)` for a caller that moves its origin: each point once rounded, a zero offset bit for bit a no-op, and on an exact grid every later result that of a run in the moved frame from the start ([contract](Engine-navigation#moving-the-origin)). `World` needs none; the caller moves its bodies.
- **Defaults keep results.** A time constant's `Relaxation` is `linear` by default, `Steering::avoidance` is `SteerAvoidance::escape` and `Steering::final_target` is `true`, the box moves' `FlushExit` is `moving_away`, `Predicates` is `filtered`, `World::rotational_sweep` is `RotationalSweep::off` and `AvoidanceSettings::guarantee` is `AvoidanceGuarantee::off`, each the behavior from before the setting, bit for bit; `exact`, `bounded_escape`, `final_target` false, `at_touch`, `on` and `hard` are opt-in.

### Same seed, same run

Two runs from the same seed and the same input give the same bits on every platform the CI builds, because every source of a difference between C libraries, standard libraries or compilers is closed:

- **Random values.** `random.h` reads the raw bits of the caller's `std::mt19937`, whose sequence the standard fixes; the standard distributions are not fixed and differ between libraries. `uniform_unit` takes the top 24 bits of one draw, so every value is exact in a float and 1 never comes up; `uniform_between` and `uniform_signed_unit` build on it, and `uniform_index(count)` reaches every index while `count` is at most 2^24 and throws for a count below one before it draws. Each uniform function takes exactly one draw, so the number of calls decides where the generator stands.

  `standard_normal` (Marsaglia's polar method, in double) takes two 32-bit draws per attempt and drops the second value, so it keeps no state; its draws are even in number and decided by the generator, and its values lie within about 9.4 of zero. `uniform_between(low, high)` checks no bounds: a nonfinite bound gives a nonfinite value, a `high` below `low` runs from `low` down to `high`, and the value can round up to `high` when the bounds are far larger than their difference. A generator shared between threads needs the caller's lock.
- **Portable math.** `detail/portable_math.h` computes `portable_log` and `portable_exp` in double from `+ - * /`, which IEEE rounds correctly, and the exact `frexp`, `round` and `ldexp`, as fdlibm does: ln 2 in two parts so that a product with any exponent is exact, then a series to below the last bit. The C libraries' `std::log` and `std::exp` differ in the last bit. `portable_log` gives minus infinity at zero, NaN for a negative value or NaN, and infinity for infinity; `portable_exp` gives infinity above about 709.78, zero below about −745.13, and NaN for NaN. They agree with the C library within two units in the last place over the swept ranges (10^-300 to 10^300, and -700 to 700). The float functions of `math.h` round a double result once, correctly except in rare double-rounding cases.
- **Exact hashing.** `Fingerprint` is a 64-bit FNV-1a over eight bytes per value, low byte first: a whole number as `std::uint64_t` (a negative one as two's complement), a float as its 32 bits, a double as its 64, text as its length and then its bytes, so `"ab"` then `"c"` differs from `"a"` then `"bc"`. `-0.0f` and `0.0f` hash differently on purpose, and any change in arithmetic or update order changes the value. It is not a cryptographic hash: two states can share a value, rarely. An empty `Fingerprint` holds the FNV-1a offset basis. `first_difference()` of two runs gives the length of the shorter when one is a prefix of the other, and `std::nullopt` when both are equal, in length too. How to compare runs and find the tick where they part is in [troubleshooting](Work-workbench#fingerprints-and-snapshots).

What breaks it: a standard distribution, `std::log` or a `std::` float function in simulation code; a build with `-ffast-math`, `-funsafe-math-optimizations` or `-fassociative-math`, which removes `advance`'s carry and the error terms of the exact sums and may narrow `kinetra::atan2` back to the C library; a target with fused multiply-add, such as `-march=haswell`, without `-ffp-contract=off`, since a fused product rounds once where two operations round twice (x86-64's baseline has none); a change of the order in which bodies are visited, as `World::remove` makes; a system switched off; and a decision that reads the log, the event log or the diagnostics, which only observe. The inline functions take the caller's flags; the out-of-line ones Kinetra's. Within a run, `exact_text.h` stores floats and doubles as the hex digits of their bits so a snapshot reads back the same bits, except that a signaling NaN may come back quiet on a platform that quiets it in passing, as WebAssembly may.

### Power-of-two scaling

A scene with every length and speed multiplied by 2^k, time unchanged, gives every position, length and speed multiplied by 2^k and every time, fraction, angle and choice unchanged, **bit for bit**: floating point multiplies, adds, divides and takes square roots exactly under such a factor, barring overflow and subnormals. It is the exact metamorphic relation of the optimization track's test foundation ([D13](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-test-foundation#d13-which-metamorphic-relations-are-exact-gates)).

A caller scales with the scene every setting that holds a length or a speed (a clearance, a cell size, a speed limit, an acceleration, gravity, `World`'s cell size) and keeps every time, count, cosine, share and mass. `kinetra_scaling_bodies` and `kinetra_scaling_motion` run each mechanism at 2^-2, 2^3 and 2^10 and compare the bits. Both runs of such a comparison must run at run time: from literals the compiler may compute one beforehand, and Clang then fuses a product and a sum into one rounding that the run at run time takes in two ([`opaque()`](https://github.com/SMB-M87/Kinetra/blob/main/tests/scaling.h)).

The relation holds for the vector geometry, contacts of every shape pair, translation sweeps, impulses, integration, `World::step`, the broad phases, raster queries, box moves (`clear_box_move` and `box_pair_time_of_impact`), `Navigation`, `WeightedGrid` and its routes, `RouteFollower`, `steer`, `priority_steer`, `avoid_collisions` and `first_contact` (with either `Relaxation`, since the exact relaxation reads times alone, either `Predicates`, since exact signs do not change under a power of two, and either `AvoidanceGuarantee`, whose stopping distances, guards and bisection scale too), the passing functions and `PassingCoordinator`, `StallDetector`, `ProgressWindows` and `tangent_steer`, with every parameter in world units scaled with the scene. These are the thresholds in world units that were constants before they became parameters; the relation needs them scaled (a gain per unit by the inverse):

| Threshold | Where | Unit | What it decides | Case |
| --- | --- | --- | --- | --- |
| Penetration slop, 0.001 | `ContactSettings::penetration_slop` (`World::contact_settings`, `resolve_contact`, `collide_grid`) | length | Penetration left uncorrected by `resolve_contact`, `collide_grid` and `World::step`'s correction passes, and the resting slop of its swept events | `an overlap correction scales with its penetration slop …` |
| Bounce speed, 0.5 | `ContactSettings::bounce_speed` (as above) | speed | Only pairs closing at least this fast bounce | `a bounce scales with its bounce speed …` |
| Coincident distance, 0.000001 | `ContactSettings::coincident_distance` (`World::contact_settings`, `collide`, `sweep_circle`, `sweep_translation`, `collide_grid`) | length | Below it a fixed normal replaces the direction between centers | `contacts scale with their coincident distance and clip depth …` |
| Clip depth, 0.00001 | `ContactSettings::clip_depth` (as above) | length | Which clipped points make up a box or polygon contact point | `contacts scale with their coincident distance and clip depth …` |
| Sweep length floor, 1 | `ContactSettings::sweep_length_floor` (`World::contact_settings`, `sweep_translation`) | length | The tolerance is 32 float epsilons times the largest of it and the scene's radii and coordinates | |
| Closing speed floor, 1 | `ContactSettings::closing_speed_floor` (`World::contact_settings`) | speed | The tolerance is 8 float epsilons times the largest of it and the pair's speeds | |
| Parallel speed, 0.000001 | `Steering::parallel_speed` (`steer`, `steer_forces`) | speed | A relative velocity component below it counts as parallel | |
| Minimum avoidance speed, 0.00001 | `Steering::min_avoidance_speed` (as above) | speed | Below it `steer` skips avoidance | `steering skips avoidance below its minimum avoidance speed …` |
| Push range, 10 | `PrioritySteering::push_range` (`priority_steer`, and `overlap_recovery`'s argument) | length | The push out of a neighbor grows within it of its center | `the overlap push of priority steering scales …` |
| Push normal distance, 0.01 | `PrioritySteering::push_normal_distance` (as above) | length | Centers within it push along the contact normal | `the overlap push of priority steering scales …` |
| Tangent push gain, 0.1 per unit; degenerate distance, 0.00001; least slowing radius, 0.01 | `TangentSteering::push_gain`, `degenerate_distance`, `min_slow_radius` (`tangent_steer`) | 1 / length; length; length | The push added to a unit direction is the gain times a gap in world units; neighbors within the degenerate distance are skipped; the slowing radius has a floor | `tangent steering scales with its push gain and lengths …` |
| Velocity tolerance, 10^-6 | `AvoidanceSettings::velocity_tolerance` (`avoid_collisions`, `reciprocal_steer`) | speed (its square: squared speed) | Which candidates on the speed and acceleration discs are accepted, ties between boundary points, infeasibility and the start of the bisection; the share along an edge in `first_hit` is unitless and stays a constant. At speeds of thousands of units per second the rounding of a candidate on a disc exceeds its default, so acceptance turns on rounding unless it is scaled | `a reciprocal crowd scales with its velocity tolerance …`, `an infeasible avoidance decision …` |
| Disc line tolerance, 10^-6 | `AvoidanceSettings::disc_line_tolerance` (as above) | squared speed | How far a disc may miss the boundary line of a half-plane the solver projects onto: infeasibility | `an infeasible avoidance decision …` |
| Feasibility tolerance, 0.00001 | `AvoidanceSettings::feasibility_tolerance` (as above) | speed | `AvoidanceResult::feasible` | |
| Route lookahead, 2 | `route_target`'s `lookahead` on a `Navigation` | length | How far past the visible corner the target lies | `route_target on a Navigation scales …` |

#### Rounding guards

The thresholds are of two kinds ([D7 of the numerical foundation](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-numerical-foundation#d7-the-tolerance-policy)). A **rounding guard** only decides whether two computed values are the same: the coincident distance, clip depth and both floors of `ContactSettings`, the three tolerances of `AvoidanceSettings`, `Steering`'s parallel and minimum avoidance speeds, `TangentSteering::degenerate_distance` and the flush of `clear_box_move` and `box_pair_time_of_impact`. A **model threshold** is a choice about the simulated world: the penetration slop and bounce speed, the push range and normal distance, the push gain and least slowing radius, the route lookahead. Each settings struct with guards carries a `ToleranceMode`. `absolute`, the default, reads the guards from their fields, as the table says.

`relative` derives each from the magnitudes it compares, `rounding_guard(k, M)`: `k` float epsilons times `M`, the largest coordinate and bounding radius of a contact pair, the solver's speed (the largest of `max_speed`, `max_acceleration · dt`, the preferred and the agent's speed, squared for the disc line) or the speeds and coordinates a steering guard compares, and ignores the fields; the floors become zero, and a guard of zero still counts an exact zero as within it. Each `k` is a named constant: the largest power of two whose guard in the default scene stays within the absolute default, so a scene of about a unit decides as before, at millimetre speeds as at a unit; except the avoidance velocity tolerance's, 4, about the absolute default at i4sim's default step, since the solver's result depends on its size (2 made i4sim's Reciprocal measurably worse, Kinetra-Lab #394).

The contract cases need at least half an epsilon for the avoidance velocity and feasibility tolerances and constrain no other guard. `clear_box_move(center, obstacle, …)` and `box_pair_time_of_impact(center_a, center_b, …)` derive their flush the same way, from 2 epsilons of both centers' coordinates. Relative guards scale with the scene by themselves: `kinetra_scaling_bodies_relative` and `kinetra_scaling_motion_relative` run both suites with every guard in `relative` and left unscaled, and a reciprocal crowd at 200 and 1600 steps per second scales bit for bit to millimetre speeds there, where the absolute guards left alone part the runs. The mode is the switch of step 3 of the [plan](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-numerical-foundation#plan-in-pull-requests): `absolute` keeps every result bit for bit until the plan's final step makes `relative` the only behavior and removes the guard fields.

Each case of the table states the relation in a scene where that threshold alone decides; the two floors and the parallel speed have none yet, as no constructed scene has been found where one decides, and the exact cases pass them scaled. A new constant in world units gets a *finding* case marked `should_fail`, until a change makes it a parameter, with today's value as its default, scales it in the case and drops the mark.

Parameters whose defaults are in world units scale only when the caller passes them scaled: the cell of `World` and `SpatialGrid` (4 units; a body spanning more than 100,000 cells throws) and of `PointIndex` (4 units; a spread over more than 16 cells per point takes larger cells), `Steering`, `AvoidanceSettings` and `AvoidanceAgent::radius`, `Navigation`'s resolution and radius, `Body`'s radius and half extents, `CollisionGrid::cell_size`, `PrioritySteering::push_acceleration`, `tangent_steer`'s speed and force, and the parameters of the table. Validation rejects radii, half extents and polygon edges below 0.0001 and polygon areas below 10^-8, so a scene scaled down far enough is refused rather than run. `MakeWay`, `RightOfWay`, `TrafficGate`, `ChunkCache` and the clocks hold no length but their parameters; they are read, not run, here.

### Exact predicates

A sign that picks a branch of the geometry, which side of a line a point lies on, whether a polygon turns the same way at every vertex, whether two segments meet, is decided by the `Predicates` of the settings that own it ([D4 of the geometry guarantee](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-geometry-guarantee#d4-exact-predicates)). `filtered`, the default, evaluates the expression as before, in float or double with the mechanism's rounding guards, so near zero rounding may flip it.

`exact` takes the sign real arithmetic gives for the same floats: `orient2d(a, b, c)` in [math.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/math.h) evaluates cross(b − a, c − a) in double, where no difference or product of floats underflows or overflows, takes its sign beyond Shewchuk's static error bound, and only within it sums the six products of floats, each exact in double, as an expansion (`detail::exact_sum_sign`). Signs of exact arithmetic do not change under a power of two, so the scaling relation holds in both modes. Measured quantities, distances, depths and velocities, stay float with their guards; only signs become exact.

| Where | Setting | The sign |
| --- | --- | --- |
| `avoid_collisions`, `reciprocal_steer` | `AvoidanceSettings::predicates` | Which side of a half-plane the solver's candidate lies on, as an exact comparison of its five terms (the two products, the plane's minimum, the relaxation and the velocity tolerance); which side of a circle pair's offset the relative velocity lies on, which picks the tangent of its constraint. The incremental solver's rate along a line is a sum of two products of floats in double, whose sign is already exact; its parallel test is a tolerance |
| `validate(const Body &, Predicates)` | The argument; `validate(body)` is `filtered` | The turn at each polygon vertex: convexity |
| `Navigation` | Its constructor, and `validate` in `rebuild` | Whether a sweep meets a box edge: with `exact`, `orient2d` of both segments' ends, with no parallel case to skip |
| `route_target` on a `WeightedGrid` | `GridRouteOptions::predicates` | Whether a waypoint lies on the ray of the straight run |
| `distance`, `penetration`, `time_of_impact` | `GeometrySettings::predicates` | GJK's side of a simplex edge, which gives its search direction, and the orientation of its simplex triangle, which decides whether the origin lies inside: whether the shapes meet. A sign of cross(w_i, w_j) for differences w = b − a of float points is the exact sum of eight float products, the triangle's of 24, behind a static filter. EPA's test of which edges a support sees takes the same signs. Which feature is nearest is a dot product, a measure, and stays double |

The shape envelopes of the ORCA planes of `avoid_collisions` (the octagon of two turned rectangles and the rounded rectangle of a mixed pair) build their corners in double and keep their own sign tests; the hard constraints of `AvoidanceGuarantee::hard` measure the exact Minkowski sums by GJK with `exact` signs instead ([guaranteed avoidance](Engine-navigation#guaranteed-avoidance)), and decide the solver's signs with `exact` whatever the settings say. `exact` costs about 1 % on a crowd of 48 circles and less among shapes, where the filter decides nearly every sign. The mode is the switch of step 3 of that plan: `filtered` keeps every result bit for bit until its final step makes `exact` the only behavior.

## Changing this module

- **A new shape or shape pair.** Add it to `collide` and the sweeps in `physics.cpp`, to `validate`, `bounds`, `local_extents`, `bounding_radius`, `inner_radius` and `Navigation::clear_body`; test in `polygon_tests.cpp` and `translation_sweep_tests.cpp`. A new `Shape` value breaks consumers' switches: record it in the *Decisions*.
- **A solver tuning constant** (passes, substeps, slop, budget). Change it with a *why*-comment, update the [physics contract](Engine-math-physics), and run `kinetra_moving_contacts`, `kinetra_sweeps`, `kinetra_behavior` and Lab's Full level (Demo steps a `World`).
- **A steering or avoidance option.** Add the field with a default that keeps today's behavior, name its unit on the field, and test both values.
- **A new time constant.** Divide its gap by `relaxation_time()` with the settings' `Relaxation`, so the exact relaxation covers it, and add its convergence case to `convergence_tests.cpp`.
- **Pitfall:** the planners disagree on touching. `Navigation` treats touching the envelope as blocked, `WeightedGrid` allows it; do not unify them without checking every consumer.

## Tests

The suites below guard the module's contracts; [core tests](Tools-tests) says how a suite is named, built and added. Two habits run through the suites, so a line below does not repeat them. A mechanism moved in from a lab runs its scenes at two world scales or more, the second at a translated origin, and is checked bit for bit against the plain computation or the hand-written code it replaced. Invalid input is checked to throw and change nothing.

**Geometry and physics**

- `kinetra_behavior` ([simulation_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/simulation_tests.cpp)): geometry and `math.h` (the C-library-independent `sin`, `cos`, `exp`, `atan2`, `asin`; `advance`; intercept time; `orient2d` and the exact sum behind it against 128-bit integer arithmetic), physics, `steer` (its bounded escape's cuts of the escape and of seek, the way around a blocked goal, the stop before a goal within the clearance, a waypoint on the way within the bounds of one or two obstacles, the same result for every order of the obstacles, walls read only by it and the mover that gives way), spatial and collision grids, the clocks, `random.h` (`standard_normal`'s draws, pinned bits and distribution, and the portable logarithm and exponential against the C library's), camera, and a 400-body stability run
- `kinetra_polygons` ([polygon_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/polygon_tests.cpp)): convex validation, with exact predicates within an ulp of collinear, exact contacts, transformed geometry, inertia, navigation around polygons, settling
- `kinetra_geometry` ([geometry_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/geometry_tests.cpp)): distance against brute force on polygons, EPA against SAT's depth and normal on 10^5 random overlapping pairs, a thin box turning fast against a wall at eight step sizes, no tunnelling with `RotationalSweep::on` (and tunnelling without it), `on` equal to `off` bit for bit without a turning box or polygon, exact signs against `orient2d`; the scaling suites hold all three and a world with the sweep
- `kinetra_sweeps` ([sweep_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/sweep_tests.cpp)): circle sweeps: timing, corners, containment, thin walls, remaining travel, bounded bounces
- `kinetra_translation_sweeps` ([translation_sweep_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/translation_sweep_tests.cpp)): every convex translation pair: timing, orientation, misses, thin walls, repeated impacts
- `kinetra_moving_contacts` ([moving_contact_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/moving_contact_tests.cpp)): moving/moving contacts: pair sweeps, crossing and overtaking, chains in time order, resting gaps, the event-budget fallback
- `kinetra_contact_response` ([contact_response_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/contact_response_tests.cpp)): elastic contacts conserving momentum and energy at 60 and 120 Hz, off-center impacts, thin-wall tunneling, a body resting on a wall
- `kinetra_world_handles` ([world_handles_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/world_handles_tests.cpp)): `World`'s handles: swap-remove, stale and forged handles, slot reuse, `clear()`, copies, the broad phase after removals, repeatable steps
- `kinetra_world_sleep` ([world_sleep_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/world_sleep_tests.cpp)): sleeping bodies: every field kept bit for bit, a seeded run against sleep kept by hand, a body resting on a sleeper, sleep through removal, copies and a throwing step

**Outside `World`**

- `kinetra_broad_phase` ([broad_phase_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/broad_phase_tests.cpp)): `BoundsCache`, `OverlapSweep` (NaN, infinite and inverted boxes included) and `WideQuery` against the plain computation over seeded runs
- `kinetra_point_index` ([point_index_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/point_index_tests.cpp)): `PointIndex` against `SpatialGrid` over the same points (with points on top of each other, on edges and one far away), the same answers under translation and another scale of world units, every neighbor within a reach against a pass over all, and refused cells, points and areas
- `kinetra_clusters` ([clusters_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/clusters_tests.cpp)): `proximity_clusters()`: none and one point, a chain joined through its middle, the reach as a distance and not along the axes, largest first with ties by the first point, points on top of each other at a reach of zero, the labels against a flood over all pairs, the same under translation and another scale, and refused reaches and points
- `kinetra_cell_grid` ([cell_grid_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/cell_grid_tests.cpp)): `CellGrid`: cover, cells of points on borders, edges and outside, neighbors at edges and corners; `spread()`: the sum kept on random `int32_t`, `int64_t` and `uint32_t` grids, the floor and amounts too small to move, no overflow near the maximum, refusals before any change, one slice changes only its cells and their neighbors, every slice in turn, independence of the cell order and recorded values
- `kinetra_flocking` ([flocking_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/flocking_tests.cpp)): `flock_forces`: no mates, mates outside the radius or at the boid's position ignored, a mate on the radius counted, each rule alone (separation by nearness, alignment zero for a zero mean velocity, cohesion's arrival), a symmetric pair equal and opposite, the cap on each rule and the sum, invalid input; `contain()`: zero in the middle, inward near each edge, corner and outside, no brake on an inward body, the cap, invalid input; recorded values
- `kinetra_box_moves` ([box_move_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/box_move_tests.cpp)): `clear_box_move` (gap, flush, corners, ties, a seeded run of 4,000 scenes, the flush derived from two centers at millimetre coordinates), `box_pair_time_of_impact` (head-on, glancing and sliding pairs, a pair inside the gap, a seeded run of 4,000 scenes for no entry, the fixed point, order and the fixed obstacle, a closing pair stepped at 200 and 1600 steps per second, the derived flush, invalid input), `FlushExit::at_touch` for both (i4sim's contact as a regression, leaving a flush axis at touching, ties and a corner flush on both, and seeded runs of 4,000 scenes, half flush on one axis, that never end overlapping on both axes deeper than flush where the default does), `box_body`, `circle_body`, `swept_path_overlaps`
- `kinetra_box_route` ([box_route_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/box_route_tests.cpp)): `fitting_point`, `shortest_clear_path` against Floyd-Warshall, `route_around_boxes` around boxes, against the node limit and over seeded routes
- `kinetra_chunk_cache` ([chunk_cache_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/chunk_cache_tests.cpp)): `ChunkCache` in three frames of other chunk sizes and origins: order, edges, margin, kept and generated chunks, limits, a throwing generator, copies

**Planning and steering**

- `kinetra_navigation` ([navigation_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/navigation_tests.cpp)): settings validation, swept clearance, exact and projected goals, the same routes at three scales, exact segment crossings, Theta* against A*
- `kinetra_weighted_navigation` ([weighted_navigation_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/weighted_navigation_tests.cpp)): weighted planning, Theta* against A* on random grids, rectangular clearance, merged borders; priority steering against a reference that tests every pair of steps, its limits, encounter and wanted velocity
- `kinetra_reservations` ([reservations_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/reservations_tests.cpp)): the roadmap of a footprint on a grid, any-angle within a sight range and SIPP's straight route on it; an edge's blocked departures against fine departures checked by time of impact, also for a conflict shorter than the time tolerance and at a reservation's first and last instant; prioritized fleets on random roadmaps, half of them any-angle, with no two planned trajectories within the clearance, by time of impact and by sampling every 5 ms; SIPP's arrival within one step of a space-time search at a 20 ms step; waiting for a standing reservation, a goal that cannot be held, an unsafe start; the same plans at twice the scale, bit for bit; invalid input
- `kinetra_route_follower` ([route_follower_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/route_follower_tests.cpp)): starting, replanning, target policies, arrival, `stop`, a throwing planner; two followers written as Demo writes them, tick for tick on a real `Navigation`; `translate` mid-trip against a trip in the moved frame, bit for bit
- `kinetra_path_smoothing` ([path_smoothing_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/path_smoothing_tests.cpp)): the shortcut's run in sight, corridor cells and portals, the funnel against a brute-force shortest path through its portals, every method on random `WeightedGrid` and `Navigation` routes without a blocked segment and fillets on their radius, the spline's fallback span by span, Chaikin's cuts inside their corners, fillets that fall back, stay sharp or undo the cut before them, scaling by powers of two bit for bit, `smoothed()` as a follower's planner, the `pursuit` target policy
- `kinetra_distance_field` ([distance_field_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/distance_field_tests.cpp)): fast marching: travel times equal to Dijkstra's along the axes through the goal, on square and rectangular cells; a point source within the first-order error of the straight-line distance; on seeded random grids the same reachable cells as Dijkstra's, times between the eight-neighbor route over its octile error and the route of side moves, a few percent from Dijkstra's on the whole with equal weights; descent along `direction()` from every reachable cell reaching the goal without entering a blocked cell; a footprint wider than a gap; determinism bit for bit; invalid input
- `kinetra_slot_tracking` ([slot_tracking_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/slot_tracking_tests.cpp)): `track_slot`: the law, the cap at the top speed, convergence onto a slot moving along a circle and onto one that stops, the offset closing at the gain's rate, determinism, invalid input
- `kinetra_heading_body` ([heading_body_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/heading_body_tests.cpp)): `step_heading_body`: full thrust ending at thrust over drag at three step sizes, a coast that slows and never reverses, the angular velocity within the turn rate and never past the ask, a keel that slips less, the turn radius of speed over rate, a half turn from rest within a bounded time, recorded bits, invalid input
- `kinetra_avoidance` ([avoidance_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/avoidance_tests.cpp)): limits, infeasibility, time units, rectangles, crowds of 2 to 16 agents, `first_contact`, the tangent side with exact predicates
- `kinetra_avoidance_shapes` ([avoidance_shape_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/avoidance_shape_tests.cpp)): turned rectangles and mixed circle/rectangle pairs, corners, corridors, rings, `first_contact` against analytic times; moved, turned and rescaled
- `kinetra_avoidance_guarantee` ([avoidance_guarantee_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/avoidance_guarantee_tests.cpp)): braking always admitted, the relaxation never past a hard constraint, a noncooperative body that keeps its velocity, swept bounds and `SweptNeighbors`, a pair that starts too close, the binding neighbor, a column of followers at Demo's slot distance and Demo's follower of tick 202, a hard-only wall, agents moved by `World::step`, power-of-two scaling bit for bit, invalid input, and each `GuaranteeMutation` letting a head-on pair touch
- `kinetra_avoidance_guarantee_property` ([avoidance_guarantee_property_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/avoidance_guarantee_property_tests.cpp)): label `slow`, about 2 s per case in Release and 20 s in Debug: no pair below the clearance in 10^6 randomized updates of cooperating crowds of circles, boxes, turned boxes and polygons among fixed walls, with `SweptNeighbors` choosing the neighbors, at steps of 1/20 to 1/1000 and scales of 1/4 to 1024, while the crowds keep moving; once with each `StepDisplacement`, the second moved by `world_step_position`
- `kinetra_reciprocal_steering` ([reciprocal_steering_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/reciprocal_steering_tests.cpp)): `reciprocal_steer` bit for bit against `steer` and `avoid_collisions` in turn, both preferred velocities, swaps past a wall and a ring of eight

**Coordination**

- `kinetra_passing_coordinator` ([passing_coordinator_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/passing_coordinator_tests.cpp)): passing plans through a minimal host: formation, side choice, obstruction, waits, priority, timeouts, cancellation, footprints of every shape; `translate` in every phase of a plan against a coordinator in the moved frame, bit for bit, on an exact grid
- `kinetra_stall_detector` ([stall_detector_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/stall_detector_tests.cpp)): stall episodes: threshold, every reason and its order, restarts, absent movers, the movers asked for only at an onset
- `kinetra_progress_windows` ([progress_windows_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/progress_windows_tests.cpp)): waiting by displacement: an oscillation waits and 11 mm/s never does at 200 to 3,200 steps per second, a step that does not divide the window, boundaries on their tick, a goal change, a tick without expected progress, partial windows, agents that leave and return, invalid input
- `kinetra_right_of_way` ([right_of_way_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/right_of_way_tests.cpp)): grant and window, pushers and head-on pairs, early ends, the shared tests with the stall detector, the clearing direction
- `kinetra_make_way` ([make_way_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/make_way_tests.cpp)): the beneficiary's route first, the nearest checked refuge and return, search limits, timeouts, cancellation, obstruction
- `kinetra_traffic` ([traffic_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/traffic_tests.cpp)): FIFO order, eligibility, grants never revoked, occupied zones, invalid snapshots
- `kinetra_graph` ([graph_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/graph_tests.cpp)): strongly connected components against brute-force reachability on seeded random graphs, the reverse topological numbering, the same result for every order and repeat of the edges, a path and a cycle of 10^5 edges without recursion; `WaitForGraph`'s cycles against brute force, their order, holders, reset and invalid waits
- `kinetra_assignment` ([assignment_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/assignment_tests.cpp)): `min_cost_assignment` against brute force over every assignment of seeded random matrices of every size up to 8 by 8, real and tied integer costs, with excluded pairs; the most pairs before the least cost; leftover rows and columns; the fixed result of tied optima; no improving exchange on 100 by 100 and 100 by 120; invalid costs

**Game search**

- `kinetra_game_search` ([game_search_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/game_search_tests.cpp)): value and line equal to plain minimax on random trees and on graphs with transpositions and rounds, Nim and tic-tac-toe, the same result twice, the budget's last complete depth
- `kinetra_monte_carlo_search` ([monte_carlo_search_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/monte_carlo_search_tests.cpp)): the minimax move on random trees, on a tree where the mean reward misleads and in Nim; the same result and generator state per seed; playouts by depth cost, by the game's policy and its rewards; ties by the game's order
- `kinetra_pursuit_game` ([pursuit_game_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/pursuit_game_tests.cpp)): retrograde values equal to minimax by layers on random numbered games and small graphs, full-depth alpha-beta equal to the table, capture on every tree and never on a cycle of four or more, the same evaluation and values on an isomorphic graph, evaluation and move order equal to breadth-first distances with and without the distance table, a game by `with_rules()` equal to one built with its rules

**Integration**

- `kinetra_convergence` ([convergence_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/convergence_tests.cpp)): the integration scheme. `integrate_velocity` and `relaxation_time` meet their contracts; an exact relaxation follows the continuous model at every step; `steer`, `avoid_collisions`, `reciprocal_steer`, `priority_steer` and `World::step` show an observed order between 0.8 and 1.2 at a sixteenth to a 128th of the time constant; at a step as long as the time constant, the exact relaxation's error stays under one step's travel and under the linear one's; an overlap escape alone is exact at every step.

  `steer`'s bounded escape is pinned on i4sim-sized encounters, several from i4sim's dumps: no turning back at 200 to 1600 steps per second, no steering into a corner or toward a neighbor that drives away within the clearance, out of the clearance between neighbors and walls, two movers passing or one giving way in a narrow corridor without a dance whichever steers first, stepping aside for a neighbor that holds the goal, a velocity that would be left subnormal ended at zero, the same path for every order of the neighbors, and the same path and time to pass at 200 and 1600 steps per second.

**Power-of-two scaling**

- `kinetra_scaling_bodies` ([scaling_bodies_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/scaling_bodies_tests.cpp)): geometry, contacts, sweeps, an impulse, `World::step`, broad phases, raster queries and box moves at 2^-2, 2^3 and 2^10, bit for bit; every tolerance and threshold of `ContactSettings` scaled ([relation](#power-of-two-scaling)). Built again as `kinetra_scaling_bodies_relative` with the rounding guards relative and unscaled ([guards](#rounding-guards))
- `kinetra_scaling_motion` ([scaling_motion_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/scaling_motion_tests.cpp)): A planned and steered walk, steering forces, priority-steered boxes on a weighted grid, one avoidance decision, passing and its coordinator, stall episodes and waiting windows, bit for bit; a reciprocal crowd, also with exact predicates, and an infeasible decision with the avoidance tolerances scaled; a route planned with exact predicates; steering's minimum avoidance speed, the overlap push and `route_target`'s lookahead scaled; tangent steering with its gain and lengths scaled; steering and an overlap escape with the exact relaxation; steering's bounded escape on every side, its cut of seek, its slide between two boxes, its way around a blocked goal, its stop before a goal within the clearance, and two agents head-on integrated; a reciprocal crowd with relative guards at 200 and 1600 steps per second up to millimetre speeds.

  Built again as `kinetra_scaling_motion_relative` with the rounding guards relative and unscaled. [scaling.h](https://github.com/SMB-M87/Kinetra/blob/main/tests/scaling.h) holds the shared factors, checks and the build's `ToleranceMode`

**Tick parts, records and stored state**

- `kinetra_pipeline` ([pipeline_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/pipeline_tests.cpp)): order, state between ticks, switches, the hook, a throwing system, `Every` and its phase, `SystemTimes` on a hand-stepped clock
- `kinetra_diagnostic_record` ([diagnostic_record_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/diagnostic_record_tests.cpp)): choices, fills, current state, handles and index keys; `RefillDiagnostics` through nine choices while paused, bit for bit against a tick that recorded everything
- `kinetra_state_machine` ([state_machine_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/state_machine_tests.cpp)): visits, hooks and their order, fresh data per change, `Memory`, changes during a visit, states that throw, copies
- `kinetra_events` ([events_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/events_tests.cpp)): `EventLog` order and recording; `ContactTracker` starts and ends, against i4sim's sorted search over a seeded run
- `kinetra_log` ([log_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/log_tests.cpp)): `Log` levels by category prefix, the level check before formatting, the ring, JSON-lines and text sinks, field kinds, escaping, and an `EventLog` written as records
- `kinetra_snapshot` ([snapshot_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/snapshot_tests.cpp)): `Fingerprint` and its golden FNV-1a values, the `Snapshot` concept in both `restored` forms, the header line and its refusals, `FingerprintHook`, `write_fault`, exact text
- `kinetra_state` ([state_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/state_tests.cpp)): `StateWriter` and `StateReader`, and each mechanism's `store_state`/`restore_state`: driven on after a restore into a fresh and a used object, cut short or changed and refused

**Ranges and conventions the suites pin**

- *Convergence:* a run's error at a step is measured against the same scenario at a step 64 times finer, standing for the continuous solution, over four time constants. Orders are read from a step of τ/16 down, where the scenarios are in the asymptotic range; coarser steps are first order but not yet proportional (error ratios 1.65 to 1.8, not 2).
- *A turn back* is an update whose acceleration across the desired direction (of either mover, in a dance) changes side from the update before, both beyond a quarter of the acceleration cap.
- *Scaling:* the suites compare bits, not values, so -0 and +0 differ. Angle, angular velocity, mass and materials do not scale, because time does not. The bounded escape scales bit for bit because its shares come from halving [0, 1], its slides from projections and its reciprocal share from doubling, none decided by a constant in world units.
- *Exact frames:* scenes of boxes, chunks, routes and labels use dyadic values that both world frames hold exactly, so a tie or an edge stays one after translation and scaling.
- *Branches in both predicate modes:* GJK, EPA and conservative advancement compute in double from the float corners with relative tolerances, so a scaled pair takes the same branches with `Predicates` fast and exact.
- *Spatial grid:* it returns exactly the boxes that overlap a query, so its cell size changes how fast it answers, not what. A grid of at most 32 boxes keeps no cells and tests every box in index order, as does a query whose cells could hold most boxes.
- *Grid cells and chunks:* the cell of a position is `floor((position - origin) / cell_size)` in float, so a position below the origin falls in the cell before it, not toward zero; the chunk of a coordinate is `floor(coordinate / size)`, so -0 lies in chunk 0. A view whose upper edge lies on a chunk boundary also makes the chunk after it resident; one that starts on a boundary does not touch the chunk before.
- *Libraries:* the mixed-world fingerprint run calls no `sin` or `cos` away from angle zero, where every C library is exact, so its recorded hash holds on every C library without fused multiply-adds. The float nearest to π/2 has a cosine of -4.37e-8, so a quarter turn is not exactly +Y. `Fingerprint`'s golden values come from Python's `struct.pack('<Q')` and the FNV-1a 64 definition, so a change of byte order, prime, offset basis or widening fails them.
- *Order of operations:* the order of `candidate_pairs()` decides ties between equal-time events and the order of the correction passes, so the merge of the fixed and moving indexes keeps it. `polyline_length` and `loop_length` add the legs in order, the closing leg last, so their bits equal the application loops they replaced. A box grown by a negative margin gives the bits of adding the margin's magnitude to `min` and subtracting it from `max`.
- *Clocks:* a fixed clock keeps the part of a tick it owes between calls (0.6 of a tick after 0.016 s at 100 ticks per second), and a pause that runs nothing leaves that debt unchanged.
- *Planning:* `route_around_boxes` adds a box's corners only when the box lies within its corner distance plus one cell of the route. Without obstacles the exact travel time is the distance; the first-order distance field's error from a point source grows with the logarithm of the distance in cells, while eight-neighbor Dijkstra is off by up to 8 % (octile) at any range. `priority_steer`'s search over a neighbor's steps keeps a rounding slack, so a neighbor creeping below float spacing far from the origin (y = 10,000) is still found.
- *Following and stalls:* with an explicit step, `track_slot` lags a slot that accelerates by about its acceleration times dt over the gain, a few thousandths of a unit. A fresh stall track starts with goal and anchor zero, so a goal at the world origin does not anchor there; a mover creeping toward it would otherwise read as a reversal.
- *Guaranteed avoidance:* the property suite also requires the crowd to move, a mean speed over all updates above a tenth of `max_speed`, so the clearance is not held by standing still.
- *State machine and log:* an exit hook that changes the state is refused and leaves no change in progress, unless the machine is free, when it leaves quietly; a throwing enter or exit hook leaves the machine not mid-change. A log category prefix covers whole parts only: `simulation` covers `simulation.x` but not `simulations`; setting a category again replaces its level, and the default moves only the others.

Exact predicates are checked in `kinetra_behavior` (`orient2d` against 128-bit integer arithmetic on near-collinear points, far from the origin and at mixed magnitudes, where float rounding errs), `kinetra_polygons` (convexity within an ulp), `kinetra_avoidance` (the tangent side), `kinetra_navigation`, `kinetra_weighted_navigation`, and the scaling suites with `exact` ([exact predicates](#exact-predicates)).

```sh
cmake --workflow --preset headless                     # build and run every simulation suite
ctest --preset dev -R '^kinetra_(navigation|weighted)'  # one area, after cmake --build --preset dev
```

Long runs and real crowds are pinned in Lab (i4sim's golden test, Demo's crowd tests).

## Open points

- With the default `RotationalSweep::off`, turning boxes and polygons are not swept, so they can still tunnel ([limits](Engine-math-physics#limits-and-verification)); `on` sweeps them and becomes the only behavior in the plan's final step.
- `World::step` has no `Predicates` of its own: its time of impact decides GJK's signs `filtered`.
- Guaranteed avoidance holds for bodies that keep their angle and move as `StepDisplacement` says; a body that turns within the update, and a noncooperative one that changes its velocity within it, are outside it. A `World` body whose step a contact event elsewhere splits rounds its position in other pieces than `world_step_position`: the rounding guard covers that for one update, the hard constraints' check of the float update does not see it. The labs' own integration and turning bodies are steps 6 and 7 of the [plan](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-geometry-guarantee#plan-in-pull-requests).
- The solver's plane for a hard constraint takes the fastest speed the discs allow, so near a neighbor an agent approaches more slowly than the constraint itself allows; a second solve with the speed found would tighten it, at the cost of a solve.
- `tangent_steer` is experimental; the caller supplies its tuning for its distance and time scales.
- The four steering models overlap and take different inputs; a shared agent-motion interface is still open.
- The shared footprint of the passing coordinator, the stall detector and the right of way (`detail/footprint.h`), an axis-aligned box centered on the body's position that covers its bounds, with the body's velocity, is how a mover of any shape takes part in their plans, so the targets a caller steers the position to are the footprint's. It takes its half extents from `position - bounds.min`, which rounds with the position: in float32 a 0.3 half extent reads 0.297 at x = 100,000. Taking them from the bounds of the body moved to the origin would avoid that, but it changes every passing and stall result by a rounding, so it waits for a change of its own.
