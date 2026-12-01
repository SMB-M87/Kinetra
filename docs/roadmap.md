# Roadmap

The backlog of Kinetra: engine work that is wanted but not finished, from agreed follow-ups to loose ideas. Work in progress is described in its design document, or for a docs-only change in its pull request; this page says what comes after it. Application work lives in the [Kinetra-Lab roadmap](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/roadmap.md).

## Table of contents

- [How to use this page](#how-to-use-this-page)
- [Now](#now)
- [Next](#next)
- [Later](#later)
- [Ideas](#ideas)

[Documentation index](README.md) · [Project overview](../README.md) · [Design documents](design/README.md)

## How to use this page

Sections, item format and the moves between sections are defined in the [documentation guide](documentation.md#roadmap). The `roadmap` skill adds, shapes and closes items, for example during a brainstorm with the user ([skill](../.agents/skills/roadmap/README.md)). A merged item is removed; its design document, or for a docs-only change its pull request, is the record.

Within each section the first item comes first. The order was proposed on 2026-11-21 together with the [Kinetra-Lab roadmap](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/roadmap.md), which is the plan for the applications, and settled with the user on 2026-11-22 ([decisions](https://github.com/SMB-M87/Kinetra/wiki/2026-11-22-roadmap-decisions)); on 2026-11-23 the user put *Leaner agentic cycle* first, in both roadmaps; the other items of that day stand at the end of their sections ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-23-roadmap-media-labs-cycle#decisions)). On 2026-11-30 the user put Lab's refactor program first in both roadmaps: its base step, the engine's internal splits beside the lab lanes, and the public split of `Runtime` last ([design](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-refactor-program.md#decisions)). Later that day the user put a lean process and documentation reset before the refactor lanes, and the engine's parts of Lab's optimization program right after them, first in *Later* ([decisions](https://github.com/SMB-M87/Kinetra-Lab/pull/227)). Lab's quality roadmap of 2026-11-18 is closed, and what it left is listed here and there.

## Now

- **Lean process and documentation reset** · docs, agents, CI, with Lab · added 2026-11-30
  Kinetra's part of Lab's [item](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/roadmap.md#now): lean agent pages, a review checklist, a short design template, finished history to the wiki, one roadmap in Lab. ccache is done.
  Done: the agent pages and the templates. On branch `ccr-b073bd11-llfvei`: the wiki workflow with the one-time move ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-12-01-wiki-history)). Next step: one roadmap in Lab.

## Next

- **Refactor program: the base step** · simulation, view, with Lab · added 2026-11-30
  The engine part of Lab's base step, before the lab lanes use it, after the [math sweep](https://github.com/SMB-M87/Kinetra/wiki/2026-11-30-math-sweep): `Pipeline<Systems...>` for the order of a tick, with a concept for a system, a time per system through a hook, a switch per system and `Every<N, System>` for a system that runs every N-th tick, `StateMachine<States...>` over a `std::variant` of state types with enter and exit hooks and a `Memory` per state that outlives a visit ([follow-up round](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-refactor-program.md#follow-up-round-after-dotios-split-merged)), `EventLog<Event>` and `ContactTracker`, and `LayerSet` over an application's enum with parents and parts.
  Next step: `Pipeline` with its timing hook, its switches and `Every<N, System>`. Where: [design, lanes](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-refactor-program.md#lanes), [the pipeline](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-refactor-program.md#the-pipeline).
- **Split the engine's large classes** · runtime, simulation, with Lab · added 2026-11-29
  From a survey on 2026-11-29, measured again on 2026-11-30: `Runtime::Impl` in `src/runtime/runtime.cpp` holds 30 fields for the window, the batched renderer, texture upload, frame read-back and frame pacing; `World::step` in `src/simulation/physics.cpp` is 144 lines with five lambdas; `kinetra/runtime/debug_view.h` bundles the debug menu, the debug shapes and the frame-time graph. Decided on 2026-11-30 ([decisions](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-refactor-program.md#the-engine)): `Runtime::Impl` into `Window`, `BatchRenderer`, `FrameReader` and `FramePacer` and `World::step` into named passes now, beside Lab's lanes, every result unchanged; last, after Lab's lanes, the public split (`runtime.renderer()`, `.pacer()`, `.reader()`) and `debug_view.h` into `debug_menu.h`, `debug_shapes.h` and `frame_time_graph.h`, with Lab following in one stack.
  Next step: the split of `Runtime::Impl`, which changes no public header.
- **Engine additions that Lab's class splits need** · simulation, with Lab · added 2026-11-29
  Gaps that an application fills by hand, each a pull request of its own in the lane of the application that needs it ([ADR 0019](decisions/0019-mechanisms-without-game-rules.md), [decisions](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-refactor-program.md#decisions)). In Demo's split: `RouteFollower`, which keeps a route, its replan timer and its arrival, with the `route_target` policy and the planner as parameters (Demo holds two followers, Dotio and i4sim one each, and adopt it as replacements). In i4sim's split: `Navigation`'s index cell derived from its resolution. As replacements after Demo's split, with a new recording: stable handles in `World` with free slots (swap-remove) in place of Demo's rebuild, sleeping bodies, rotated obstacles in reciprocal avoidance, and `steer` combined with `avoid_collisions`. Contact events come as `ContactTracker` in the base step.
  Depends on: Lab's lanes.
- **Mechanisms of one application** · simulation, view, runtime, with Lab · added 2026-11-29
  Rule-free code with one user moves in the lane that splits its application, made general first, with the application's values as arguments ([decisions](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-refactor-program.md#i4sim)): i4sim's sweep over overlapping boxes, its box swept along a polyline and box body over an area, its menu rows that write through a setter, its cached border query, the clip of a box move that keeps a gap, the route refinement for a rectangular footprint, the nearest point where a footprint fits and its label stack; Demo's chunk cache, its fixed box and circle bodies and its drawing of any `Body`; Dotio's three moved in its phase ([design](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-dotio-classes.md)): `OccupancyRaster`, `grid_cell` with `grid_cell_center`, and `lead_angle`. Layer sets come as `LayerSet` in the base step. The capture tool's intercept time, its `lead_offset`, moves as `intercept_time` beside `lead_angle` with its arithmetic, in the capture lane. The capture tool's software canvas stays in Lab.
  Depends on: Lab's lane for each application.
- **A synthetic input device and the place of a menu row** · runtime, launcher, with Lab · added 2026-11-30
  The engine part of Lab's capture lane ([decisions](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-refactor-program.md#the-capture-tool)): `SyntheticInput`, which turns key, button and wheel state into one `Input` per frame with each edge once, with every test here (53 hand-set edges) and in Lab moved to it; and `DebugMenu::row_point` and `SettingsOverlay::row_point`. `launcher_frame()` is dropped: it existed for Lab's tour, which since 2026-11-30 stays as it is and only has to compile.

## Later

- **Optimization: the numerical foundation** · simulation, with Lab · added 2026-11-30
  Results that converge as the time step shrinks: an explicit integrator, exact time of impact for moving bodies, and one tolerance policy instead of local epsilons, each checked by Lab's statistical harness at several steps. Lab's *Optimization 2* ([item](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/roadmap.md#later)).
  Depends on: Lab's test foundation (*Optimization 1*).
- **Optimization: geometry and avoidance with a guarantee** · simulation, with Lab · added 2026-11-30
  GJK and EPA for convex and rotated shapes, exact geometric predicates, a broad phase (sweep and prune or a BVH) beside `SpatialGrid`, and reciprocal avoidance over the Minkowski sum of rectangles that is collision-free by construction. Lab's *Optimization 3*.
  Depends on: the numerical foundation.
- **Optimization: planning, fields and assignment** · navigation, with Lab · added 2026-11-30
  Rule-free algorithms for Lab's *Optimization 4* and *5*: multi-agent path finding with reservations in space and time (safe-interval path planning, windowed conflict-based search), any-angle search (Theta*), flow fields by fast marching, assignment (the Hungarian method, min-cost flow) and cycles of a wait-for graph (Tarjan), each measured against plain A* or a greedy baseline. Absorbs *Measure and improve weighted route search*: expanded nodes, time and route availability on identical inputs belong to the baseline comparison.
  Depends on: geometry and avoidance.
- **Optimization: game search** · simulation, with Lab · added 2026-11-30
  A generic minimax with alpha-beta and a Monte Carlo tree search over a state type and a move generator that the application supplies, without game rules ([ADR 0019](decisions/0019-mechanisms-without-game-rules.md)), for Dotio's enemies with a strength setting in Lab's *Optimization 6*.
  Depends on: planning, fields and assignment.
- **Speed up shared simulation paths in long headless runs** · simulation, with Lab · added 2026-11-27
  Use reproducible Lab runs to find where the engine spends time in steering, collision checks and spatial queries. Reduce per-tick cost and verify that faster runs preserve the expected behavior. The engine already supplies the typed rate controls, frame pacing and tick budget used by windowed labs.
  On 2026-11-28 the stall detector's legs, `SpatialGrid`'s cells and small grids, and repeated steering validation made a million i4sim ticks 23–35% faster, every result unchanged ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-28-i4sim-engine-hotspots)); hotspot 12 then tested a body's fields together and rebuilt small grids without their cells, 6–12% fewer i4sim instructions ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-28-i4sim-hotspot-12)); hotspot 14 added `ValidBody`, which steering takes without validating it again, and `overlap_recovery()`, with which i4sim computes priority steering's other forces only for a view, 11–13% fewer ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-28-valid-bodies)); hotspot 16 gave `StallMover` a `ValidBody`, which a caller moves with `ValidBody::move_to()`, checking only its motion, so the stall detector no longer validates every mover every step, 2.0–2.6% fewer ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-28-stall-valid-bodies)); hotspot 18 let a caller pass the detector a `StallProgress` per mover, its position, goal, count and state, and the movers in full only in a step in which an episode starts, 4.4–5.0% fewer ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-29-stall-progress)).
  Next step: paused on 2026-11-29, after hotspot 18, when the user replaced Lab's target of a million i4sim ticks per second by thorough tests: parallel sweeps, a physical time step and convergence, which Lab finished on 2026-11-30 ([sweeps](https://github.com/SMB-M87/Kinetra-Lab/blob/main/labs/i4sim/tests/README.md#sweeps), [convergence checks](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-i4sim-convergence-checks.md)). Resume when a sweep is noticeably slow, starting from the shares after hotspot 18 on `3840x2400`: `steer` 12.9% with what it calls, `SpatialGrid::query` 10.2%, `SpatialGrid::rebuild` 5.0% (19.3% on `8640x4800`) and the stall detector 4.8% ([open points](https://github.com/SMB-M87/Kinetra/wiki/2026-11-29-stall-progress#open-points)). See [engine timing](engine/runtime.md#sessions-and-timing).
  Depends on: the optimization items above, which change the algorithms it would speed up.
- **No default footer position in `MenuLayout`** · launcher · added 2026-11-27
  `MenuLayout::footer_center(float x = 150)` defaults to EXIT on a page without LAUNCHER; on a page with LAUNCHER, 150 is the gap between LAUNCHER and EXIT, so a caller that clicks EXIT through the default misses without an error. Drop the default and let callers take the place from `LaunchMenu::footer_x()`, which Kinetra-Lab's tour and tests already do. Found in the review of #70.
## Ideas

Wishes of the user, not yet agreed or shaped. Each needs a design session (`grilling`) before it moves up.

- **Android runtime** · runtime, build, with Lab · added 2026-11-21
  Run the runtime, and so Kinetra-Lab, on Android. SDL2 supports Android, but the runtime asks for an OpenGL 3.3 core context with `#version 330 core` shaders (`src/runtime/runtime.cpp`), which Android does not offer: it needs an OpenGL ES 3.0 path. Touch has to map onto Kinetra's input types, and the build needs the NDK and a Gradle wrapper.
  Open questions: which devices, whether an emulator in CI is enough, and whether the overlays work with touch. Today Kinetra and Lab support Linux and Windows; nothing may imply Android support before it is tested.
- **3D rendering** · runtime, view, with Lab · added 2026-11-21
  Kinetra is a 2D engine, by its identity in [AGENTS.md](../AGENTS.md#identity-and-scope) and the history in [ADR 0001](decisions/0001-independent-2d-foundation.md). 3D rendering needs a depth buffer, meshes, a perspective camera and lighting shaders next to the 2D renderer. This changes a boundary, so it needs an ADR.
  Open questions: only 3D rendering of the existing simulation, or 3D math and physics too; a separate module next to 2D or one renderer for both; own math or a library such as glm. Motivated by the Lab idea of a 3D Skatepark lab.
- **Documentation as a site** · docs, with Lab · added 2026-11-21
  The user asked whether the docs could move to the GitHub wiki. Pages that change with the code stay in `docs/`; finished history moves to the wiki since 2026-11-30 (*Lean process and documentation reset*). What remains is a browsable read-only copy of the current pages, assessed in Lab's idea of the same name.
