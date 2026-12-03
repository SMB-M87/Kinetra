# Simulation

The headless half of Kinetra (`Kinetra::Simulation`): geometry, rigid-body physics, spatial queries, path planning, steering, local avoidance, traffic admission, the order of an application's tick, its states, its events, which of its contacts are new and what its debug views read of each body. Applications such as those in Kinetra-Lab link it to move bodies and agents without any window, so their rules can be tested in plain unit tests.

## Table of contents

- [Purpose and scope](#purpose-and-scope)
- [Concepts](#concepts)
- [Structure](#structure)
- [How it works](#how-it-works)
- [Invariants and contracts](#invariants-and-contracts)
- [Changing this module](#changing-this-module)
- [Tests](#tests)
- [Open points](#open-points)

[Project overview](../../README.md) · [Documentation index](../../docs/README.md)

## Purpose and scope

The module supplies reusable motion mechanisms: what happens when bodies touch, how an agent finds a route around obstacles, how it steers along that route, how two agents pass each other, who may enter a shared zone first, how elapsed time becomes fixed simulation ticks, in which order the parts of a tick run, what a tick diagnosed per body for a debug view and how that follows a choice made while paused, which state an agent is in, what happened in a tick and which contacts started or ended. It depends only on the C++ standard library.

Not here: drawing, input and windows ([runtime](../runtime/README.md); Simulation does not link it), and every application policy: world generation, goal selection, retry and replanning schedules, update rates, AI decisions and units conversion. Those belong to the consumer, as the [responsibility map](../../docs/architecture.md#responsibility-map) lists.

## Concepts

| Term | Meaning |
| --- | --- |
| World units | The length unit of positions and sizes. The engine never fixes it; i4sim, for example, works in millimeters |
| Seconds, or caller time units | Physics uses seconds. `avoid_collisions`, `PrioritySteering` and `tangent_steer` take any time unit the caller uses consistently, such as simulation ticks. Every value with a time in it is a setting, so a caller whose tick can change length converts them all: among them `Steering::travel_speed`, `PrioritySteering::response_time` and `push_acceleration`, and `AvoidanceSettings::overlap_horizon` |
| World space | Y points up; positive angles rotate counterclockwise, in radians |
| Body | A rigid shape (`circle`, `box` or convex `polygon`) with a motion mode (`fixed`, `controlled`, `dynamic`); a value type |
| Contact | Normal (from the first body toward the second), point and penetration of two touching bodies |
| Sweep | The earliest fraction of a straight movement at which two shapes touch, used to stop fast bodies tunnelling |
| Broad phase | Cheap bounding-box overlap that limits which pairs get an exact contact test: `SpatialGrid` inside `World`, and `BoundsCache`, `OverlapSweep` and `WideQuery` for an application that moves its bodies itself |
| Clearance envelope | A circle (`Navigation`) or rectangle (`WeightedGrid`) swept along a path segment; touching a wall is blocked or allowed per planner |
| Box move | The move of an axis-aligned box in one tick, outside `World`: the part of it that keeps a gap to an obstacle (`clear_box_move`), and a box swept along a polyline (`swept_path_overlaps`) |
| Chunk | A square cell of a world generated around a view, such as Demo's terrain; `ChunkCache` holds the resident ones, and what a chunk contains is the caller's |
| Box route | A `WeightedGrid` route of an axis-aligned box taken around other boxes that stand on it, through their corners (`route_around_boxes`), and the point in a cell where the box fits (`fitting_point`) |
| Acceleration result | Steering functions return an acceleration; the caller integrates it. None of them moves a body |
| Conflict zone | An application-defined area that one agent at a time may enter; `TrafficGate` decides who |
| Tick system | One part of an application's tick: a type with `run(Context&)` on the application's own context type. `Pipeline` runs a fixed list of them in order |
| Diagnostic record, choice, refill | What a tick diagnosed per body for the debug views (forces, aids); the choice says what it records (forces on or off; aids of no body, the selected one or every body). `DiagnosticRecord` knows the choice it was filled for, and `RefillDiagnostics` fills it again from the tick's kept inputs when the choice changes while no tick runs |
| State, memory | A state is a type of the application that holds the data of one visit; `StateMachine` holds one of a closed set. A state's `Memory` is the part of its data that outlives a visit |
| Trip, planner, target policy | A trip is one mover's travel to a goal along a route; `RouteFollower` keeps it. The planner (position and goal to waypoints) and the target policy (which waypoints are passed and where to steer) are the caller's, given with each call |
| Event | A value of the application's own type that says what happened in a tick; `EventLog` keeps them in order and no decision reads them |
| Contact pair | Two ids of the application that touch in a tick, unordered; `ContactTracker` says which pairs start and end |

## Structure

```mermaid
flowchart TD
    Math["math.h<br/>Vec2, Segment, Aabb (header-only)"]
    Grid["spatial_grid.h<br/>SpatialGrid"]
    Physics["physics.h<br/>Body, Contact, World, sweeps, box moves"]
    CGrid["collision_grid.h<br/>CollisionGrid"]
    Nav["navigation.h<br/>Navigation, route_target"]
    WGrid["weighted_grid.h<br/>WeightedGrid, route_target"]
    Raster["occupancy_raster.h<br/>OccupancyRaster"]
    Steer["steering.h<br/>steer, priority_steer, tangent_steer, reciprocal_steer"]
    Avoid["avoidance.h<br/>avoid_collisions"]
    Traffic["traffic.h<br/>TrafficGate"]
    Passing["passing.h<br/>passing lanes and guard"]
    Coordinator["passing_coordinator.h<br/>PassingCoordinator"]
    Stall["stall_detector.h<br/>StallDetector"]
    Right["right_of_way.h<br/>RightOfWay"]
    MakeWay["make_way.h<br/>MakeWay"]
    Clock["clock.h<br/>FixedClock, TickClock, RunClock, TickBudget (header-only)"]
    Random["random.h<br/>uniform values from a seeded generator (header-only)"]
    Pipeline["pipeline.h<br/>Pipeline, Every, SystemTimes (header-only)"]
    Diagnostics["diagnostic_record.h<br/>DiagnosticRecord, RefillDiagnostics (header-only)"]
    States["state_machine.h<br/>StateMachine (header-only)"]
    Events["events.h<br/>EventLog (header-only)"]
    Contacts["contacts.h<br/>ContactTracker"]
    Follower["route_follower.h<br/>RouteFollower (header-only)"]
    Broad["broad_phase.h<br/>BoundsCache, OverlapSweep, WideQuery"]
    BoxRoute["box_route.h<br/>fitting_point, shortest_clear_path, route_around_boxes"]
    Chunks["chunk_cache.h<br/>ChunkCache (header-only)"]
    Grid --> Math
    Physics --> Grid
    Broad --> Physics
    CGrid --> Physics
    Nav --> Physics
    Steer --> Physics
    Steer --> Avoid
    WGrid --> Math
    BoxRoute --> WGrid
    BoxRoute --> Physics
    Raster --> CGrid
    Raster --> WGrid
    Avoid --> Math
    Passing --> Physics
    Coordinator --> Passing
    Coordinator --> Grid
    Stall --> Physics
    Right --> Stall
    MakeWay --> Math
    Follower --> Math
    Chunks --> Math
    Diagnostics --> Pipeline
    Diagnostics --> Physics
```

*Takeaway:* physics, planning and steering build on one geometry header, and steering on avoidance for `reciprocal_steer`; the diagnostic record takes the tick system from the pipeline and the body handle from physics; the weighted grid, avoidance, traffic admission, the clocks, the seeded uniform values, the pipeline, the state machine, the event log, the contact tracker, the route follower and the chunk cache stand alone, so a consumer can use one without the others.

| Public header | Source | Responsibility | Contract |
| --- | --- | --- | --- |
| [math.h](../../include/kinetra/simulation/math.h) | header-only | Vectors, segments, circles and bounding boxes; angles, polylines and the Y mirror | [Math and physics](../../docs/engine/math-physics.md) |
| [spatial_grid.h](../../include/kinetra/simulation/spatial_grid.h) | [spatial_grid.cpp](spatial_grid.cpp) | Rebuildable AABB index with sorted, unique query results; the boxes it holds, by index | [Math and physics](../../docs/engine/math-physics.md#collision-and-queries) |
| [physics.h](../../include/kinetra/simulation/physics.h) | [physics.cpp](physics.cpp) | Body validation and `ValidBody`, contacts, impulses, integration, sweeps and `World` stepping; the moves of axis-aligned boxes outside `World`; a box or circle body at a position (`box_body`, `circle_body`) | [Math and physics](../../docs/engine/math-physics.md), [Box moves](#box-moves) |
| [broad_phase.h](../../include/kinetra/simulation/broad_phase.h) | [broad_phase.cpp](broad_phase.cpp) | The broad phase of an application that moves its bodies itself: `BoundsCache` (bounds per body, remembered for rotated boxes that did not move), `OverlapSweep` (the pairs of a list of boxes that overlap) and `WideQuery` (a `SpatialGrid` query over a wider area, kept for the areas inside it) | [Broad phase outside World](#broad-phase-outside-world) and [Math and physics](../../docs/engine/math-physics.md#collision-and-queries) |
| [chunk_cache.h](../../include/kinetra/simulation/chunk_cache.h) | header-only | `ChunkCache`: the resident chunks of a world generated in square chunks around a view, each generated by the caller once while it stays resident; `ChunkCoordinate` and `ChunkRange` | [Chunks around a view](#chunks-around-a-view) and [Math and physics](../../docs/engine/math-physics.md#collision-and-queries) |
| [collision_grid.h](../../include/kinetra/simulation/collision_grid.h) | [collision_grid.cpp](collision_grid.cpp) | Bodies against an occupancy grid; first blocked fraction of a segment; the cell of a position and the center of a cell | [Math and physics](../../docs/engine/math-physics.md#collision-and-queries) |
| [navigation.h](../../include/kinetra/simulation/navigation.h) | [navigation.cpp](navigation.cpp) | A* over swept circular clearance, string pulling and route following | [Navigation](../../docs/engine/navigation.md#planning-and-following) |
| [weighted_grid.h](../../include/kinetra/simulation/weighted_grid.h) | [weighted_grid.cpp](weighted_grid.cpp) | Congestion-weighted A* with a rectangular footprint; merged free-space borders | [Navigation](../../docs/engine/navigation.md#weighted-grids-and-priority-steering) |
| [box_route.h](../../include/kinetra/simulation/box_route.h) | [box_route.cpp](box_route.cpp) | Routes of an axis-aligned box on a `WeightedGrid`: the point of a cell where it fits, the shortest path along edges a test accepts, and a grid route taken around boxes that stand on it | [Routes of a box among boxes](#routes-of-a-box-among-boxes) and [Navigation](../../docs/engine/navigation.md#weighted-grids-and-priority-steering) |
| [occupancy_raster.h](../../include/kinetra/simulation/occupancy_raster.h) | [occupancy_raster.cpp](occupancy_raster.cpp) | A raster of walls whose `WeightedGrid` and `CollisionGrid` view follow every write | [Navigation](../../docs/engine/navigation.md#occupancy-raster) |
| [steering.h](../../include/kinetra/simulation/steering.h) | [steering.cpp](steering.cpp), [priority_steering.cpp](priority_steering.cpp) | `steer` (arrival and predictive avoidance) and `steer_forces` (its parts, the wanted velocity and the encounter), `priority_steer`, `overlap_recovery` and `constrain_borders` (axis-aligned boxes and walls), `tangent_steer` (experimental); every one but `tangent_steer` also takes `ValidBody`; `reciprocal_steer` and `reciprocal_steer_forces` (`steer`'s arrival as the preferred velocity of `avoid_collisions`) | [Navigation](../../docs/engine/navigation.md#contracts) |
| [avoidance.h](../../include/kinetra/simulation/avoidance.h) | [avoidance.cpp](avoidance.cpp) | ORCA-style velocity selection under speed and acceleration limits; `first_contact`, the neighbor that touches first | [Navigation](../../docs/engine/navigation.md#reciprocal-local-avoidance) |
| [passing.h](../../include/kinetra/simulation/passing.h) | [passing.cpp](passing.cpp) | Head-on conflict timing, lane candidates and obstruction checks | [Navigation](../../docs/engine/navigation.md#predictive-passing) |
| [passing_coordinator.h](../../include/kinetra/simulation/passing_coordinator.h) | [passing_coordinator.cpp](passing_coordinator.cpp) | Plan lifecycle of head-on passing: formation, waits, outcomes | [Navigation](../../docs/engine/navigation.md#predictive-passing) |
| [stall_detector.h](../../include/kinetra/simulation/stall_detector.h) | [stall_detector.cpp](stall_detector.cpp) | Episodes of sustained lack of progress and the evidence at their onset; the push and head-on tests, the input check the right of way shares, and the direction in which a head-on holder's neighbor clears its leg | [Navigation](../../docs/engine/navigation.md#stall-detection) |
| [right_of_way.h](../../include/kinetra/simulation/right_of_way.h) | [right_of_way.cpp](right_of_way.cpp) | A temporary right of way for a stalled mover that a neighbor pushes back or opposes head-on | [Navigation](../../docs/engine/navigation.md#right-of-way) |
| [make_way.h](../../include/kinetra/simulation/make_way.h) | [make_way.cpp](make_way.cpp) | Temporary yielding trips, checked refuges and return | [Navigation](../../docs/engine/navigation.md#making-way) |
| [traffic.h](../../include/kinetra/simulation/traffic.h) | [traffic.cpp](traffic.cpp) | Occupancy-aware FIFO admission to one conflict zone | [Navigation](../../docs/engine/navigation.md#traffic-admission) |
| [clock.h](../../include/kinetra/simulation/clock.h) | header-only | `FixedClock`: elapsed seconds to whole simulation ticks, with a bounded backlog; `TickClock`: a rate in ticks per second to the ticks due, at most a limit; `RunClock`: a `TickClock` the user can pause and step by one tick, which also says when a run resumed and how far drawing may blend toward the next tick; `TickBudget`: the ticks that fit in a share of a frame, from their measured cost; `ticks_in`: the whole ticks a duration in seconds lasts at a rate, at least one | [Sessions and timing](../../docs/engine/runtime.md#sessions-and-timing) |
| [pipeline.h](../../include/kinetra/simulation/pipeline.h) | header-only | `Pipeline`: the systems of a tick in a fixed order on the application's context, each switchable off at run time, with an optional hook around each system; `Every`: a system that runs another on every N-th tick; `SystemTimes`: the hook that sums the seconds of each system | [Tick pipeline](#tick-pipeline) and the header's `///` summaries |
| [diagnostic_record.h](../../include/kinetra/simulation/diagnostic_record.h) | header-only | `DiagnosticRecord`: per body the application's forces and aids of a fill, the choice it records and the choice it was filled for, whether it is current and whether it can be filled again; `DiagnosticChoice`, `AidedBodies`; `RefillDiagnostics`: the step that fills it again from the kept inputs | [Diagnostics of a paused simulation](#diagnostics-of-a-paused-simulation) and the header's `///` summaries |
| [state_machine.h](../../include/kinetra/simulation/state_machine.h) | header-only | `StateMachine`: one current state out of a closed set of state types, with enter and exit hooks on a change, a `Memory` per state that outlives a visit, and changes during a visit that keep the visited state alive until it returns | [State machines, events and contacts](#state-machines-events-and-contacts) and the header's `///` summaries |
| [events.h](../../include/kinetra/simulation/events.h) | header-only | `EventLog`: the events of the application's own type in the order they were added, with recording that pauses and resumes and events built only while it records | [State machines, events and contacts](#state-machines-events-and-contacts) and the header's `///` summaries |
| [contacts.h](../../include/kinetra/simulation/contacts.h) | [contacts.cpp](contacts.cpp) | `ContactTracker`: the pairs that touch, start and end from one tick to the next, ascending | [State machines, events and contacts](#state-machines-events-and-contacts) and the header's `///` summaries |
| [route_follower.h](../../include/kinetra/simulation/route_follower.h) | header-only | `RouteFollower`: one mover's trip along a route, with its goal, the waypoints ahead, the time until the next plan and the arrival; the planner and the target policy are parameters | [Route following](../../docs/engine/navigation.md#route-following) and the header's `///` summaries |
| [random.h](../../include/kinetra/simulation/random.h) | header-only | Uniform values from the raw bits of a seeded `std::mt19937` that the caller owns: a value in [0, 1), in [-1, 1) or between two bounds, and an index; one draw each, the same on every standard library | The header's `///` summaries |

The header summaries (`///`) state each function's units, preconditions and errors; the contract pages explain the behavior in depth.

The `World` owns its bodies by value and indexes them with its own grid:

```mermaid
classDiagram
    class World {
        +add(Body) size_t
        +insert(Body) BodyHandle
        +remove(BodyHandle)
        +body(size_t) Body
        +body(BodyHandle) Body
        +sleep(BodyHandle)
        +wake(BodyHandle)
        +asleep(BodyHandle) bool
        +step(float)
        +gravity Vec2
    }
    class Body {
        +Shape shape
        +Motion motion
        +Vec2 position
        +Vec2 velocity
    }
    class SpatialGrid
    class Contact {
        +Vec2 normal
        +Vec2 point
        +float penetration
    }
    class BodyHandle {
        +uint32 slot
        +uint32 generation
    }
    World "1" *-- "0..*" Body : stores by value
    World ..> BodyHandle : names a body across removals
    World "1" *-- "2" SpatialGrid : broad phase
    World ..> Contact : resolves detected contacts
```

*Takeaway:* there is no shape hierarchy; `Shape` and `Motion` are enums on one value type, and contacts are results, not objects with identity. A body's identity is its `BodyHandle`, which survives the removal of other bodies; its index is only its place in the order `step` visits. Whether a body sleeps is a flag of the world per body, not a field of `Body`.

## How it works

**Physics step.** `World::step` splits the step in two substeps. Each substep applies gravity and acceleration, then moves all bodies along one shared timeline: it finds the earliest approaching contact among swept pairs, advances everyone to that moment, resolves the pair's velocities, and repeats until the substep is used up or its event budget runs out. Six discrete correction passes then push apart remaining overlaps, rebuilding the broad phase after each pass because a correction can create a new contact. In `physics.cpp` each of these is a named pass that `World::step` calls in order: `integrate_forces`, `run_swept_events` (which picks each event with `earliest_swept_event`) and `correct_overlaps`; the broad phase stays in `World` and reaches a pass as two callables. The broad phase keeps the fixed bodies in an index of their own, rebuilt only when the caller has changed, added or removed one of them since the last step or a removal moved one to another index, and indexes the moving bodies again for every event and pass; a query merges both indexes, so the pairs still come in body-index order, which breaks ties between equal-time events. The [physics update flow](../../docs/engine/math-physics.md#physics-update-flow) draws this, and its *Collision and queries* section explains the tolerances. A sleeping body is made a fixed one for the step, before the fixed index is checked, so that the same sleepers keep the index from step to step; afterwards its motion and every field that a step writes in a fixed body are put back ([sleep](../../docs/engine/math-physics.md#sleeping-bodies)).

*Why a shared timeline:* resolving pairs one by one at their own impact times lets a third body pass through a pair that has not been resolved yet. Advancing everything to the earliest event keeps chains of contacts in order. The cost is the event budget: when bodies bounce more than `8 * moving bodies` times in a substep, the rest of the travel is dropped (`sweep_budget_exhausted()`), which favors containment over exact distance.

**Path planning.** `Navigation::rebuild` rasterizes a bounded area and caches, per grid point, whether the clearance circle fits, which of the eight neighbors are reachable by a swept segment, and which connected region a point belongs to. `path` then runs A* over those cached links and shortens the grid staircase by string pulling, testing every shortcut against the original geometry. Caching once per terrain change is what keeps a crowd of agents planning in one frame cheap; the region labels let an occupied goal snap to the nearest point that is actually reachable. Every length inside the planner, the cell of its obstacle index included (four steps, or more where a sweep across the area would span too many cells), is a number of grid steps, so a caller plans in its own units, millimeters or meters, by choosing the resolution and radius in them ([contract](../../docs/engine/navigation.md#contracts)). The [planning flow](../../docs/engine/navigation.md#planning-and-following) shows the full decision tree.

**Steering and avoidance.** Planning gives waypoints; local mechanisms turn them into acceleration each step:

| Mechanism | Input | Output | Use when |
| --- | --- | --- | --- |
| `steer` | Any bodies, seconds | Acceleration with arrival and predictive avoidance | General agents following `route_target` |
| `priority_steer` | Axis-aligned boxes and walls, caller time units | Overlap, prediction and seek forces, wall-constrained; `overlap_recovery` gives the overlap force alone | Rectangular movers on a grid (i4sim) |
| `avoid_collisions` | Circles and rectangles of fixed orientation, axis-aligned or turned, caller time units | A velocity and acceleration within limits, plus feasibility | Crowds that must share avoidance reciprocally |
| `reciprocal_steer` | The agent and neighbors as `avoid_collisions` takes them, a target, caller time units | `avoid_collisions`' result for `steer`'s arrival as the preferred velocity, bit for bit the two called in turn | Agents that seek a target among neighbors that share avoidance (Demo) |
| `tangent_steer` | Any bodies, caller time units | Acceleration from tangent springs | Experiments only; no collision-free guarantee |

The four models overlap and take different inputs; a decision on one shared agent-motion interface is still open.

Each model can show a view what decided its acceleration, which Lab draws as force arrows:

| Mechanism | Diagnostics |
| --- | --- |
| `steer` | `steer_forces` returns `SteerForces`: `seek`, `separation`, `avoidance` (zero unless an obstacle lies ahead, which it then replaces the others with) and the `acceleration` that `steer` returns, bit for bit; `desired`, the velocity seek aims for; and `encounter`, the obstacle of the nearest hit with the time and both positions where the expanded bounds meet |
| `priority_steer` | `SteeringForces`: `border`, `collision`, `predictive`, `seek` and the `acceleration`; `desired`; and `encounter`, the neighbor of the soonest first overlapping pair of steps, with the agent at its step and the neighbor at its own |
| `avoid_collisions` | The bounded `acceleration` of the chosen velocity and `feasible`; the caller, which chose the preferred velocity, compares the acceleration toward it with the result. ORCA picks no neighbor, so `first_contact` names the one that touches first at the current velocities within the horizon, for the bodies a view draws |
| `reciprocal_steer` | `reciprocal_steer_forces` returns `ReciprocalSteerForces`: `desired` and `seek` as `steer` has them, the `preferred` velocity, `alone` (what `avoid_collisions` chooses toward it with no neighbor) and the `result`, bit for bit; the neighbor to draw is `first_contact`'s |
| `tangent_steer` | The acceleration alone |

An encounter (`encounter.h`) names its neighbor by its index in the span the caller passed, so the caller maps it to its own bodies. `desired` and `encounter` are values the solvers' loops compute already: neither changes an acceleration.

A caller that does not draw them calls `steer`, or `overlap_recovery` for i4sim's case, and pays for nothing more.

### Broad phase outside World

`World::step` has its own broad phase. An application that moves its bodies itself, with `collide` and `resolve_contact` or a test of its own, writes the three steps before that narrow phase by hand: the bounds of every body, the pairs of bodies whose bounds overlap, and for each body the fixed boxes near it. [broad_phase.h](../../include/kinetra/simulation/broad_phase.h) holds them, each made for bodies that move little from one tick to the next.

```mermaid
flowchart LR
    B["bodies of a tick"] --> C["BoundsCache::of(id, body)<br/>= bounds(body)"]
    C --> S["OverlapSweep::pairs(boxes)<br/>= every overlapping pair, ascending"]
    C --> W["WideQuery::query(index, area, slack)<br/>= index.query(area)"]
    I["SpatialGrid of fixed boxes"] --> W
    S --> N["the caller's narrow phase"]
    W --> N
```

*Takeaway:* each step returns exactly what the plain computation returns and only saves its cost; what touching means stays with the caller.

- **Bounds.** `BoundsCache::of(id, body)` is `bounds(body)`. An unrotated box is its position plus and minus its half extents, with the same bits; a rotated box costs a sine and a cosine, so its bounds are remembered under the caller's `id` until its position, half extents or angle change. Other shapes are computed every time.
- **Pairs.** `OverlapSweep::pairs(boxes)` returns every pair of indices whose boxes overlap, touching included, ascending. It sorts the boxes by their left edge and tests each box against the later ones that start no later than its right edge. The order is kept from call to call: when the boxes moved little, an insertion sort puts it right in about one comparison per box; when they were rearranged, a full sort takes over after eight moves per box. The pairs are sorted at the end, so the kept order never shows in a result. A NaN left edge has no place in the order, and every pair is tested then.
- **Fixed boxes near a body.** `WideQuery` asks a `SpatialGrid` about the area grown by a slack on every side and keeps the ids. While the areas that follow lie inside that wider area, `candidates()` returns the kept ids, a superset for a caller that tests each candidate itself, and `query()` picks from them the ids whose boxes overlap the area, which are the ids the index would write. The slack is the caller's, in world units: near the distance a body covers in the ticks one answer should last, since a larger slack asks the index less often and returns more candidates each time. A wider area that the index rejects for its size falls back to the exact query. The query holds ids, not the index, so the caller calls `clear()` after a rebuild.

*Why they return the plain result exactly:* a broad phase that is only faster can replace the plain computation anywhere without a second look at the results. The three come from i4sim's motion tick, whose recorded runs pin every bit of a result ([refactor program](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-refactor-program#i4sim)).

### Box moves

An application that moves axis-aligned boxes itself, as i4sim moves its movers, asks two things of a move before it makes it: how much of it keeps clear of what stands near, and whether a box would cross an area along a whole route. [physics.h](../../include/kinetra/simulation/physics.h) answers both for one obstacle at a time; which obstacles to ask about, and what to do with the answer, stay with the caller.

```mermaid
flowchart TD
    A["clear_box_move(offset, move, extent, gap, flush)"] --> L["per axis, the region the center may not enter:<br/>extent + gap, or as close as the box is<br/>when it is closer but no deeper than flush"]
    L --> I{"inside it on both axes?"}
    I -- "yes, as after a contact" --> O["cut the approaching component<br/>on the axis it overlaps least"]
    I -- no --> S{"does the move enter it?"}
    S -- "no, or only touches its edge" --> K["the move unchanged"]
    S -- yes --> C["cut the component of the axis it enters last<br/>at the point of entry; keep the other"]
```

*Takeaway:* a cut never turns the box: each component is the move's own or a share of it, so a box that meets an obstacle slides along it instead of stopping.

- **Keeping a gap.** `clear_box_move(offset, move, extent, gap, flush)` takes the pair as an offset between centers and the sum of both half extents, so it is the same wherever the pair stands. The box may come no closer than `extent + gap` on an axis. A box closer than that already, a box flush against the obstacle, or one that rounding left a hair inside, may come no closer than it is, which lets it slide along or leave; `flush` is how deep a hair may be, near the rounding of a position in the caller's world. Several obstacles take a loop of the caller's: a cut can turn the move toward an obstacle tested before, so i4sim repeats its tests until nothing changes.
- **A box along a route.** `swept_path_overlaps(from, path, extent, other)` sweeps the box from `from` through each point of `path` and asks `swept_box_overlaps` per leg, so a route that bends around a box does not hit it although its bounds cover it. Touching is clear and an empty path crosses nothing. A caller that has many obstacles asks a `SpatialGrid` for those near each leg with `swept_box_bounds(from, to, extent)` and tests each.
- **An area as a box.** `box_body(area)` is the box `Body` over an `Aabb`, for the functions that take a box as a `Body`. `box_body(position, half_extents, motion)` and `circle_body(position, radius, motion)` make the box or circle at a position with a motion that a layout places, a wall or a pillar with `Motion::fixed`; unlike `box_body(area)`, they validate what they make.

*Why gap and flush are arguments:* both depend on the caller's unit. i4sim keeps 0.05 mm to a neighbor and 0.001 mm to a wall, each more than the rounding of a position on its largest floor, and counts 0.001 mm inside as flush ([refactor program](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-refactor-program#i4sim)).

### Routes of a box among boxes

`WeightedGrid::path()` plans around blocked cells only. A box that has to pass other boxes standing on the grid, such as parked or stalled bodies, needs more: [box_route.h](../../include/kinetra/simulation/box_route.h) takes a grid route around them, and says where in a cell a box fits.

```mermaid
flowchart TD
    R["route_around_boxes(grid, start, route, obstacles, options)"] --> C{"each leg from start clear of<br/>the grid and of every box grown by clearance?"}
    C -- yes --> K["the route as it is"]
    C -- no --> N["nodes: start, last waypoint, every waypoint,<br/>and the clear corners of each box near the route"]
    N --> L{"more than max_nodes?"}
    L -- yes --> E["no route"]
    L -- no --> D["shortest_clear_path(nodes, the same edge test)"]
    D --> P["the shortest clear path, or no route"]
```

*Takeaway:* a route that is clear comes back with its bits, so a caller can ask for every route and pays for the search only where a box stands in the way.

- **Edges.** An edge is clear when `WeightedGrid::clear()` accepts it for the box's half extents and the box swept along it, grown by `clearance`, overlaps no obstacle (`swept_box_overlaps`). Touching is clear, as on the grid.
- **Corners.** A corner lies `half_extents + obstacle half extents + corner_margin` from an obstacle's center on each axis, so the box passes it at `corner_margin` beyond touching; one where the box does not stand clear is left out. Only an obstacle near the route adds corners: one whose center is closer to a leg than the length of that sum plus the larger side of a cell. The waypoints keep the route's way through the grid; the corners let the box pass tight beside a box, where a cell center or a circle around the box would not fit.
- **Search.** `shortest_clear_path(nodes, clear)` is Dijkstra over the dense graph of the nodes, from the first to the second, with up to n² edge tests for n nodes; `max_nodes` bounds n, counted after each obstacle's corners. It takes any edge test, so a caller with other obstacles can use it alone.
- **Where a box fits.** `fitting_point(grid, target, half_extents)` returns the point of the target's cell nearest to the target where the box stands clear, from four: per axis the target's coordinate or that coordinate moved into the cell, half the box from its sides (the cell's center on an axis where the box is wider than the cell). A box in the way of one side only moves along one axis.

*Why the values are options:* the clearance, the corner margin and the node limit are i4sim's tuning (2 mm, 3 mm and 256), where these come from; the cell size the "near" test reads is the grid's own (`WeightedGrid::cell_size()`). i4sim's recorded runs pin every bit of a result ([refactor program](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-refactor-program#i4sim)).

### Chunks around a view

A world too large to hold, such as Demo's endless terrain, is generated in square chunks around what the viewer sees, and each chunk is generated from its coordinate alone, so it is the same whenever it comes back. [chunk_cache.h](../../include/kinetra/simulation/chunk_cache.h) keeps the resident ones; what a chunk holds and how it is generated stay with the caller.

```mermaid
flowchart TD
    U["update(view, margin, generate)"] --> V{"view within() the limit<br/>and margin not negative?"}
    V -- no --> T["std::invalid_argument, nothing changed"]
    V -- yes --> R["range(view, margin): chunk_of(min) to chunk_of(max),<br/>margin chunks more on every side"]
    R --> M{"more than maximum_chunks?"}
    M -- yes --> T
    M -- no --> G["generate each missing chunk, x before y"]
    G --> E["evict the chunks outside the range, add the new ones"]
```

*Takeaway:* a chunk that stays in range is never generated again, and nothing changes until every new chunk exists.

- **Coordinates.** Chunk (x, y) covers `x * chunk_size` to `(x + 1) * chunk_size` on X, and the same on Y. `chunk_of(point)` floors `point / chunk_size` in float, so a point on an edge belongs to the chunk after it; `area(chunk)` is the chunk's box. The chunks are ordered by x, then y, which is the order `chunks()` iterates and `update()` generates in: an application that adds a chunk's bodies to a world, or spawns in each new chunk, does so in that order.
- **Limits.** The three values are the application's, given at construction: the chunk size, the coordinate limit and the maximum of chunks. A view beyond ±`coordinate_limit` throws, which keeps the chunks where floats still place a chunk's contents finely; a range of more than `maximum_chunks` throws, which bounds the memory of a view zoomed far out. `within(area)` says whether a view passes the first check, so a caller can treat a body beyond the limit as it likes instead of catching.
- **Generating outside the cache.** `range(area)` is the set of chunks an area touches, resident or not, so a caller can ask its generator about a far area without making it resident, as Demo checks whether a teleport's destination is free.

*Why the generator comes with each call:* the cache holds values only, so a copy is an independent cache with nothing that points back at its owner; the owner, which holds the seed, passes its generator where it updates.

### Tick pipeline

An application's tick is a fixed order of parts: move the player, stream the world, decide, move the rest. `Pipeline<Context, Systems...>` holds those parts as systems, by value, and runs them in the order they are listed on one context, a type of the application that carries references to its simulation, the tick's input and what the systems tell each other or the caller. The order is a compile-time list, so a tick reads as one type, and a system is checked against the context by the `TickSystem` concept when the pipeline is named.

```mermaid
flowchart LR
    T["tick: pipeline.run(context, hook)"] --> S0["system 0"]
    S0 --> S1["Every#lt;3, Decide#gt;<br/>Decide on calls 3, 6, …"]
    S1 --> S2["system 2"]
    S2 --> D["context: what the tick did"]
    H["hook: before(i), after(i)<br/>(SystemTimes reads a clock)"] -.-> S0 & S1 & S2
    X["disable(i): a debug switch"] -.->|skipped, state kept| S2
```

*Takeaway:* the order is fixed by the type; a switched-off system is not called at all, and the hook only watches.

- **Switches.** Every system starts on; `disable(i)` and `enable(i)` switch one at run time, and `all_enabled()` says whether one is off. A system that is off is not called, so its state, such as an `Every`'s phase, waits where it was. Switching is a debug function: an application offers it in its debug menu only, never in a setting, blueprint, sweep or the command line, and says in its summaries when a run had a system off. Where a setting already switches a behavior, the setting stays its switch.
- **Every N-th tick.** `Every<N, System>` counts its own calls and runs `System` on the N-th, the 2N-th and so on, as Dotio's enemies decide on every third tick. The wrapped system writes what it did to the context itself; `ran()` also says whether the last call ran it.
- **Timing.** `run(context, hook)` calls `hook.before(i)` and `hook.after(i)` around each system that runs. `SystemTimes<Count>` reads `std::chrono::steady_clock`, or a clock the caller passes, and sums the seconds per system until `clear()`, for a debug view of where a frame's time goes. A hook writes nothing the simulation reads, and the plain `run(context)` passes an empty hook that the compiler removes.

*Why a template, not a list of calls:* every lab writes its tick this way, so one form makes a tick's order, its debug switches and its timing read the same in each ([refactor program](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-refactor-program#the-pipeline)). The cost is longer compiler messages when a system does not fit its context.

### Diagnostics of a paused simulation

The debug views of a lab draw what its steering took into account per body (the aids: where it looked, what it wanted, which neighbor it answers) and the parts of its result (the forces). A tick records them only for the bodies the view chooses, because computing them for every body costs a headless run time for nothing. A paused simulation runs no tick, so a body selected, or a layer turned on, while paused would show nothing, or the old body's aids, until the world runs again. `DiagnosticRecord<Aids, Forces, Key>` holds the record and the bookkeeping that makes the choice show at once; the replay of a tick's steering reads the lab's own inputs and stays in the lab.

```mermaid
sequenceDiagram
    participant V as debug view
    participant R as DiagnosticRecord
    participant T as tick (Pipeline)
    participant F as RefillDiagnostics (each frame)
    V->>R: choose(forces, aided, selected)
    T->>R: begin(bodies, kept)
    T->>R: start_aids / set_forces for aided() bodies
    Note over V,F: paused: no tick runs
    V->>R: select(other body)
    F->>R: needs_refill()? yes: restart()
    F->>F: Replay::run: steer again from the kept inputs, move nothing
    F->>R: start_aids / set_forces
    R-->>V: aids(body), forces(body)
```

*Takeaway:* the record knows what it was filled for, so a frame's refill step costs one comparison until the choice changes, and then gives bit for bit what the last tick would have recorded under the new choice.

- **The choice.** `DiagnosticChoice` holds whether forces are recorded, for which bodies aids are (`AidedBodies::none`, `selected` or `all`) and the selected body; the selection counts only under `selected`. The views set it through `record_forces()`, `record_aids()`, `select()` or `choose()`, and a fill records exactly `records_forces()` and `aided(body)`.
- **Current.** `begin(bodies, inputs)` drops every entry and fills for the choice of that moment; `filled()` keeps that choice and `current()` compares the two. Switching forces or aids off drops them and is current at once; switching on, or another selection under `selected`, waits for a fill.
- **Kept inputs and refill.** Under `DiagnosticInputs::kept` the record keeps the fill's keys, and `needs_refill()` is true when the choice differs from the fill. `RefillDiagnostics<Replay>` is the named step: a tick system whose `run(context)` then calls `restart()` and the lab's replay, which steers the same bodies again from the inputs the tick kept, records and moves nothing. It runs once per frame after the frame's ticks, also in a frame without one, so it is not a system of the tick's pipeline, which a paused frame does not run; a lab calls it directly or puts it in a `Pipeline` of its frame's steps. `forget()` ends the refills when the bodies change, as streaming does; a replay that throws forgets too, so a view never shows half a choice.
- **Keys.** An entry is stored per slot (`DiagnosticSlot`) with its key: a `BodyHandle` by default, where a stale handle in a reused slot finds nothing, or an index (`std::size_t`). `NoForces` is the forces type of a lab that writes its forces into its own bodies, which the motion reads; the record then holds only the aids and the choice of forces.

**When a lab keeps its inputs, and when it records always.** One rule for every lab:

1. **Replay by default.** A lab whose debug views read diagnostics per body records them for the choice, keeps what the fill read, and refills through `DiagnosticRecord` and `RefillDiagnostics`.
2. **Keep always** when keeping costs less than 1 % of the ticks per second of the lab's largest headless benchmark, as when the tick builds the inputs anyway and the lab moves them instead of copying them (Demo keeps its tick snapshot).
3. **Keep opt-in** when keeping costs 1 % or more (i4sim copies each steered mover's bodies and target: 4 % in its large factory benchmark). Keeping is then off by default, so headless runs, sweeps and recordings copy nothing, and the interactive view turns it on before its first tick.
4. **Record always**, with no record choice and no replay, only when a fill cannot be replayed without moving the world, because the step that diagnoses also moves the body and its neighbors, and recording every body costs next to nothing; the choice then only says what the view draws (Dotio's enemies record their wanted velocity, contacts and searched bounds every update).

Recording, keeping and refilling only observe: a run is the same tick for tick under every choice, which each lab pins with a run that records everything against one that records nothing.

*Why in Kinetra:* Demo and i4sim wrote this bookkeeping twice, and it holds no game rule ([ADR 0019](https://github.com/SMB-M87/Kinetra/wiki/2026-11-29-decision-0019-mechanisms-without-game-rules)); which bodies a lab steers, what its aids hold and how it replays stay in the lab.

### State machines, events and contacts

Three mechanisms that every lab wrote by hand: an enemy's or an agent's closed set of states, a log of what happened, and which contacts are new ([refactor program](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-refactor-program#decisions)). None holds a game rule: which states exist, what an event says and what touching means stay with the application.

**State machine.** `StateMachine<States...>` holds one value of a `std::variant` of the application's state types, the first one at the start. Each state type holds the data of one visit, so `change<Next>(context, args...)` starts that data afresh: it builds `Next`, calls `on_exit` on the state it leaves and `on_enter` on `Next`, each with the context when the hook takes one. The current state is read through `visit`, `is` and `get_if`.

```mermaid
sequenceDiagram
    participant O as owner (context)
    participant M as StateMachine
    participant R as Recover (current)
    participant P as Pursue (next)
    O->>M: visit(decide)
    M->>R: decide(...)
    R->>M: change#lt;Pursue#gt;(owner)
    M->>R: on_exit(owner), memory back to the machine
    M->>P: memory of Pursue in, on_enter(owner)
    Note over M: is#lt;Pursue#gt;() from here on
    R-->>M: decide returns
    M->>M: Recover destroyed, Pursue stored
```

*Takeaway:* a state can change the state from its own code; the change holds at once, and the state that made it lives until its visit returns.

- **Memory.** A state type may declare a nested `Memory` and a member `memory` of it (`StateWithMemory`): data that outlives a visit, as Dotio's recovering enemy keeps the shelter search that failed. The machine keeps one per state type, moves it into the state on entry and back on exit; `memory<State>()` reads or sets it while the state is not current, as on a respawn.
- **A change during a visit.** A decision changes the state from inside `visit` and returns. Kinetra keeps the visited state object alive, in a `std::list` that never moves it, until the outermost visit returns; only then is it destroyed. A hook that changes the state throws `std::logic_error`.
- **Exceptions.** When building the next state or its exit hook throws, nothing changed; when its enter hook throws, the machine is in the new state. States must move without throwing, since the machine moves them after a visit.

*Why a variant, not an enum with a table:* the data of one visit belongs to its state and starts afresh with it, which an enum leaves to the owner to reset by hand; Lab chose the variant for every closed set of states.

**Event log.** `EventLog<Event>` appends the application's events in order and hands them out as a span. It only observes: no decision reads it, so recording can be stopped and started without changing a run, and `add_from(make)` builds an event only while it records, for events that cost something to build.

**Contact tracker.** `ContactTracker::update(pairs)` takes the pairs that touch in a tick, unordered and in any order, and reports `touching()`, `started()` and `ended()` in ascending order. A caller that finds its pairs in ascending order, as i4sim does, pays no sort. The tracker compares ids as given, so an id must name the same thing in the next tick; `clear()` forgets every contact when ids change meaning.

**Route following.** `RouteFollower` keeps the state every application wrote by hand around `route_target`: the goal, the waypoints ahead, the time until the next plan and the arrival. It calls a planner and a target policy that the caller passes with each call, so it holds no rule and depends only on `math.h`; the [contract and its settings](../../docs/engine/navigation.md#route-following) are with navigation.

**Traffic admission.** `TrafficGate::update` receives complete snapshots of who requests a zone and who physically occupies it. Occupancy beats the queue: an agent inside the zone blocks new admission even after cancelling. A grant is never revoked, because an approaching agent may no longer be able to stop outside. Geometry, braking and deadlocks between zones stay with the application.

## Invariants and contracts

- **Headless.** No source here includes SDL, OpenGL or a Lab header; the external consumer builds this target without the runtime.
- **Determinism.** No function keeps a random generator or global mutable state, so equal inputs give equal outputs on one machine. The uniform values of `random.h` come from a generator the caller seeds and passes in, and from its raw bits, which the C++ standard fixes, never from a standard distribution, which differs between standard libraries. Cross-machine bitwise equality is not promised, but angles, rotations and exponentials do not depend on the C library, except in rare double-rounding cases and under `-ffast-math`: simulation code calls `kinetra::sin`, `kinetra::cos`, `kinetra::exp`, `kinetra::atan2` and `kinetra::asin` from `math.h`, never the `std::` functions on floats, and takes a length from `std::sqrt`, never from `std::hypot` ([limits](../../docs/engine/math-physics.md#limits-and-verification)).
- **Validation at the boundary.** Public entry points validate their input and throw `std::invalid_argument` (or `std::out_of_range` for indices), before changing state. `Navigation::rebuild`, for example, checks the area and every obstacle before it replaces its snapshot, so a rejected rebuild leaves the previous one in use. `local_extents`, `bounding_radius` and `bounds` do not validate, nor do `swept_box_overlaps`, `swept_path_overlaps` and `box_body(area)`, `BoundsCache::of`, which returns what `bounds` returns, and `OverlapSweep::pairs`, which takes any boxes as a test of every pair does. `route_around_boxes` checks its points and options, not the obstacles, of which it reads only the position and half extents, as `swept_box_overlaps` does. The header summaries say which functions throw what.
- **Values, not references.** `World` and `Navigation` copy the bodies they are given. `CollisionGrid` is the one borrowed view: its cell span must outlive the query.
- **Stable handles, movable indices.** A `World` body keeps its `BodyHandle` until it is removed or the world cleared. `remove` swap-removes: the last body takes the removed body's index, which changes the order `step` visits and so later results; every other index stays. Without removal an index stays until `clear()`. The order, the handles and the results follow only from the bodies and the order of the calls ([contract](../../docs/engine/math-physics.md#bodies-in-a-world-indices-and-handles)).
- **Sleep is the caller's.** `World::sleep` and `wake` change only a flag that moves with the body; the world never sleeps or wakes a body itself. During `step` a sleeping body is a fixed one, and afterwards every field is as before, bit for bit; a world in which nothing sleeps steps as before ([contract](../../docs/engine/math-physics.md#sleeping-bodies)).
- **Steering never integrates.** Every steering and avoidance function returns an acceleration (and `avoid_collisions` also a velocity); the caller owns the clock and the integration step.

## Changing this module

- **A new shape pair or shape.** Add it to `collide` and the sweep functions in `physics.cpp`, to `validate`, `bounds`, `local_extents`, `bounding_radius` and `inner_radius`, and to `Navigation::clear_body`. Add cases to `polygon_tests.cpp` and `translation_sweep_tests.cpp`. A new `Shape` value breaks every consumer's switch; record it in the pull request's *Decisions*.
- **A tuning constant in the solver** (passes, substeps, slop, budget). Change it in `physics.cpp` with a *why*-comment, update the numbers in the [physics contract](../../docs/engine/math-physics.md), and run `kinetra_moving_contacts`, `kinetra_sweeps` and the 400-body case in `kinetra_behavior`. Lab's Demo tests step a `World`; run Lab's Full level too.
- **A new steering or avoidance option.** Add the field with a default that keeps today's behavior, document its unit on the field, and test both the default and the new value. Changing an existing default changes every consumer that relies on it.
- **Pitfall:** the planners disagree on touching. `Navigation` treats touching the envelope as blocked; `WeightedGrid` allows it. Do not unify them without checking every consumer.

## Tests

| Suite (CTest prefix) | Target | Covers |
| --- | --- | --- |
| `kinetra_behavior` | `kinetra_tests` | Geometry, physics, `steer`, grids, fixed clock, tick clock and budget, camera, invalid input and a 400-body stability run |
| `kinetra_polygons` | `kinetra_polygon_tests` | Convex validation, contacts, inertia, navigation around polygons |
| `kinetra_sweeps` | `kinetra_sweep_tests` | Circle sweeps: timing, corners, containment, thin walls |
| `kinetra_translation_sweeps` | `kinetra_translation_sweep_tests` | Every convex translation pair |
| `kinetra_moving_contacts` | `kinetra_moving_contact_tests` | Moving/moving contacts, chains, resting gaps, the event-budget fallback |
| `kinetra_broad_phase` | `kinetra_broad_phase_tests` | The broad phase outside `World` at two world scales, each against the plain computation: cached bounds with the bits of `bounds()` for every shape, for boxes that move, grow, turn or stand still; the overlapping pairs of boxes that drift, are rearranged or hold a NaN, an infinite edge or an inverted box; a wide query along a walk, inside and outside its wider area, without slack, with a wider area the index rejects, with invalid input and after `clear()` |
| `kinetra_box_moves` | `kinetra_box_move_tests` | Box moves at two world scales: a move kept short of the gap, past a corner or to its edge; a head-on move stopped at the gap; the axis entered last cut and the other kept, `y` on a tie; the gap kept beside the obstacle, a box inside the gap or up to `flush` inside touching that comes no closer but leaves, a box inside on both axes; a seeded run that keeps a box out of the region it started outside of; invalid input. `box_body` over an area; `box_body` and `circle_body` at a position, each motion, and what `validate()` rejects; a box swept along a path that hits on one leg, bends around a box, touches its edge or is empty |
| `kinetra_chunk_cache` | `kinetra_chunk_cache_tests` | The chunk cache in three frames of other chunk sizes and origins: the chunks a view touches and their order, edges on a chunk boundary, the margin, chunks kept, evicted and generated only when missing, the maximum of chunks, invalid views and margins, a generator that throws, a point to its chunk and back, ranges at the edge of `int`, and copies |
| `kinetra_world_handles` | `kinetra_world_handles_tests` | `World`'s handles: swap-remove that moves only the last body, stale handles after removal, slot reuse and `clear()`, forged handles, copies, the broad phase after removals, a world after removals against one built in its order, and the same calls giving the same steps |
| `kinetra_world_sleep` | `kinetra_world_sleep_tests` | `World`'s sleeping bodies: every field kept through steps and a woken body going on from it, a seeded run of sleeps, wakes, a removal and an insertion bit for bit against sleep kept by hand (in place, translated and at two other scales), a body resting on a sleeper, the sign of zero fields under contact, a sleeper the caller moves, sleep through swap-remove, `insert`, `clear` and copies, unknown handles and a step that throws |
| `kinetra_box_route` | `kinetra_box_route_tests` | Routes of a box among boxes at two world scales, the second moved by whole cells: the fitting point at the target, moved along one axis or both, the tie order, a box wider than the cell, none outside or in a blocked cell; the shortest clear path around a wall, the first of two equal ways, against Floyd-Warshall over seeded scenes, the edges it asks about; a route returned as it is, taken around a box through its corners, closer than the clearance, on the side the grid leaves room, through its own waypoints, near and far boxes against the node limit, invalid input, and a seeded run of grid routes among boxes |
| `kinetra_navigation` | `kinetra_navigation_tests` | Settings validation, swept clearance, exact and projected goals, corner lookahead |
| `kinetra_weighted_navigation` | `kinetra_weighted_navigation_tests` | Weighted grid planning, raster route targets, footprints, borders and priority steering |
| `kinetra_passing_coordinator` | `kinetra_passing_coordinator_tests` | Passing plans at two world scales: completion, side choice, obstruction, waits, priority between plans, mover states, both timeouts, cancellation and retry delays, footprints of every shape, slow braking, queries beyond the grid |
| `kinetra_make_way` | `kinetra_make_way_tests` | Alternate routes, nearest checked refuge, bounded searches, deadlines, cancellation, obstruction and checked return |
| `kinetra_right_of_way` | `kinetra_right_of_way_tests` | The right of way at two world scales: grant and window, a new window at once, no grant, early end, the end on a new goal, none for a holder's pusher or for a mover whose pusher holds one, a shorter span in mover order, the shared push test for one mover and every mover, the head-on grant, its turns and the shared head-on test, the push before a head-on neighbor, and the clearing direction; at one scale a window past the clock's end and invalid input |
| `kinetra_stall_detector` | `kinetra_stall_detector_tests` | Stall episodes at two world scales: threshold and end, every reason and its order, restarts, absent movers, invalid input, the movers asked for only at an onset |
| `kinetra_avoidance` | `kinetra_avoidance_tests` | Limits, infeasibility, rectangles and crowds of 2 to 16 agents |
| `kinetra_avoidance_shapes` | `kinetra_avoidance_shape_tests` | Turned rectangles and shaped mixed pairs: the axis-aligned results turned with the scene, a rounded corner left and passed along its diagonal, velocities that stay out of the swept envelope, a circle through a corridor of turned walls, rings of rectangles turned alike and apart, `first_contact`, reciprocal ties and invalid input; moved, turned and at other scales |
| `kinetra_reciprocal_steering` | `kinetra_reciprocal_steering_tests` | `reciprocal_steer` and its parts against `steer` and `avoid_collisions` called in turn, both preferred velocities, `Steering`'s own avoidance ignored, two agents past a turned wall and a ring of eight, invalid input; moved, turned and at other scales |
| `kinetra_traffic` | `kinetra_traffic_tests` | FIFO order, eligibility, occupancy and invalid snapshots |
| `kinetra_pipeline` | `kinetra_pipeline_tests` | The tick pipeline: order, state between ticks, copies, switches and their invalid indices, the hook around each system that runs, a thrown system, `Every` on its N-th calls with its phase kept while switched off, and `SystemTimes` on a clock stepped by hand |
| `kinetra_diagnostic_record` | `kinetra_diagnostic_record_tests` | The diagnostic record: the choice and its equality, a fill over several bodies, current after each switch, refills only from kept inputs, handles after a removal and a reused slot, index keys without forces, invalid input, and `RefillDiagnostics` through nine choices while paused, bit for bit against a tick that recorded everything, with a throwing replay and in a `Pipeline` |
| `kinetra_state_machine` | `kinetra_state_machine_tests` | The state machine: start state, visits, hooks with and without a context and their order, fresh data per visit, memory kept across visits and set from outside, changes during a visit, a hook that changes the state, states that cannot be built, left or entered, and copies |
| `kinetra_route_follower` | `kinetra_route_follower_tests` | The route follower at two world scales: the three ways a trip starts, the replan time and the plan at its end, the target policy and an empty route, both goal and both failed-plan policies, plans the caller asks for, arrival, `stop` and `drop_route`, copies, invalid input and a throwing planner that change nothing, and two followers written by hand as Demo writes them, tick for tick on a real `Navigation` |
| `kinetra_events` | `kinetra_events_tests` | The event log: order, stop and start, events built only while recording, clear and move-only events; the contact tracker: start and end, reversed and repeated pairs, a pair with itself, clear, and a seeded run against i4sim's sorted search |

```sh
cmake --workflow --preset headless                     # build and run every simulation suite
ctest --preset dev -R '^kinetra_(navigation|weighted)'  # one area, after cmake --build --preset dev
```

Not covered here: behavior over long application runs and real crowds. Lab's i4sim golden test and Demo crowd tests pin that. The [test guide](../../tests/README.md) has the full map.

## Open points

- Rotating boxes and polygons are swept without rotation, so they can still tunnel ([limits](../../docs/engine/math-physics.md#limits-and-verification)).
- `tangent_steer` is experimental. The caller supplies priority and tangent steering tuning for its distance and time scales.
- The shared footprint of the passing coordinator and the stall detector (`detail/footprint.h`) takes its half extents from `position - bounds.min`, which rounds with the position: in float32 a 0.3 half extent reads 0.297 at x = 100,000. Taking them from the bounds of the body moved to the origin would avoid that, but it changes every passing and stall result by a rounding, so it waits for a change of its own.
