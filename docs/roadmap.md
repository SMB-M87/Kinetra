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

Within each section the first item comes first. The order was proposed on 2026-11-21 together with the [Kinetra-Lab roadmap](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/roadmap.md), which is the plan for the applications, and settled with the user on 2026-11-22 ([decisions](design/2026-11-22-roadmap-decisions.md)); on 2026-11-23 the user put *Leaner agentic cycle* first, in both roadmaps; the other items of that day stand at the end of their sections ([design](design/2026-11-23-roadmap-media-labs-cycle.md#decisions)). Lab's quality roadmap of 2026-11-18 is closed, and what it left is listed here and there.

## Now

- **The foundation: shared mechanisms move to Kinetra** · simulation, view, runtime, launcher, with Lab · added 2026-11-29
  The engine's part of Lab's [item of the same name](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/roadmap.md#now), under [ADR 0019](decisions/0019-mechanisms-without-game-rules.md): the mechanisms that Demo, Dotio and i4sim share move into Kinetra, in a stack of five steps, each a pull request here with Lab's use of it. (1) Uniform values from a seeded engine, and seconds to whole ticks. (2) Run control around `TickClock` (pause, single tick, rate, tick cap) and the blend of the poses before and after a tick. (3) The half of Lab's shared helpers that holds no Lab policy: debug-menu sections and layer rows, input without keys, the pause of a modal panel, the camera shift, zoom steps, the inspector's layout, and route lines. (4) Small geometry helpers that the applications write two to six times. (5) One launcher frame with supplied input and time, a synthetic input device, and the screen point of a menu row.
  Steps 1 and 2 are built: `simulation/random.h` and `ticks_in` (merged, #96), and `RunClock` in `clock.h` on `refactor/run-control`. The poses before and after a tick stay in the applications: each keeps its own rule for when a pose is stale, and the blend is `lerp`. Step 3 is built on `refactor/shared-view-helpers`: the helpers of Lab's shared code for the debug menu, input, camera, inspector layout and route lines. What the applications hold themselves (menu rows that write through a setter, a layer set with parts, camera pan, pixels to a world length) follows as step 3b. Next step: step 3b, then steps 4 and 5. Where: [design](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-29-code-structure.md#the-foundation), one `refactor/<topic>` branch per step.

## Next

## Later

- **Speed up shared simulation paths in long headless runs** · simulation, with Lab · added 2026-11-27
  Use reproducible Lab runs to find where the engine spends time in steering, collision checks and spatial queries. Reduce per-tick cost and verify that faster runs preserve the expected behavior. The engine already supplies the typed rate controls, frame pacing and tick budget used by windowed labs.
  On 2026-11-28 the stall detector's legs, `SpatialGrid`'s cells and small grids, and repeated steering validation made a million i4sim ticks 23–35% faster, every result unchanged ([design](design/2026-11-28-i4sim-engine-hotspots.md)); hotspot 12 then tested a body's fields together and rebuilt small grids without their cells, 6–12% fewer i4sim instructions ([design](design/2026-11-28-i4sim-hotspot-12.md)); hotspot 14 added `ValidBody`, which steering takes without validating it again, and `overlap_recovery()`, with which i4sim computes priority steering's other forces only for a view, 11–13% fewer ([design](design/2026-11-28-valid-bodies.md)); hotspot 16 gave `StallMover` a `ValidBody`, which a caller moves with `ValidBody::move_to()`, checking only its motion, so the stall detector no longer validates every mover every step, 2.0–2.6% fewer ([design](design/2026-11-28-stall-valid-bodies.md)); hotspot 18 let a caller pass the detector a `StallProgress` per mover, its position, goal, count and state, and the movers in full only in a step in which an episode starts, 4.4–5.0% fewer ([design](design/2026-11-29-stall-progress.md)).
  Next step: paused on 2026-11-29, after hotspot 18, when the user replaced Lab's target of a million i4sim ticks per second by thorough tests: parallel sweeps, a physical time step and convergence ([Lab's item](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/roadmap.md#next)). Resume when a sweep is noticeably slow, starting from the shares after hotspot 18 on `3840x2400`: `steer` 12.9% with what it calls, `SpatialGrid::query` 10.2%, `SpatialGrid::rebuild` 5.0% (19.3% on `8640x4800`) and the stall detector 4.8% ([open points](design/2026-11-29-stall-progress.md#open-points)). See [engine timing](engine/runtime.md#sessions-and-timing).
- **No default footer position in `MenuLayout`** · launcher · added 2026-11-27
  `MenuLayout::footer_center(float x = 150)` defaults to EXIT on a page without LAUNCHER; on a page with LAUNCHER, 150 is the gap between LAUNCHER and EXIT, so a caller that clicks EXIT through the default misses without an error. Drop the default and let callers take the place from `LaunchMenu::footer_x()`, which Kinetra-Lab's tour and tests already do. Found in the review of #70.
- **Measure and improve weighted route search** · navigation, with Lab · added 2026-11-27
  Separate route-search cost from the Lab's occupancy weights and local clearance policy. Compare expanded nodes, execution time and route availability on identical weighted and unweighted inputs. Consider a work budget if the measurements show it helps. Measure the effect on route validity and on contacts and blockages in Lab runs.
  Next step: profile i4sim's current route search on a long run and turn a representative costly search into a headless engine fixture. See [weighted grid API](../include/kinetra/simulation/weighted_grid.h) and [Lab's routing comparison](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/roadmap.md#later).
- **Show the neighbor behind a predicted encounter** · simulation, with Lab · added 2026-11-28
  Steering's forces now reach every lab as arrows (`steer_forces`, `SteeringForces`, the force arrows of `debug_arrow.h`; [design](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-28-steering-force-arrows.md)), but a predictive or avoidance force does not say which neighbor caused it. Evaluate whether `steer_forces`, `priority_steer` and `avoid_collisions` can name that neighbor cheaply, for a line from the agent to it. `tangent_steer`, which no lab calls, still returns only its acceleration.
  Next step: find where each solver picks its nearest encounter (`steer`'s nearest hit, `priority_steer`'s prediction loop) and what a returned index would cost a headless run.
- **Engine additions that Lab's class splits need** · simulation, with Lab · added 2026-11-29
  Gaps that an application fills by hand, from the survey of 2026-11-29 ([design](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-29-code-structure.md#problem)); each is closed in a pull request of its own, with its own design, in the phase of the application that needs it ([ADR 0019](decisions/0019-mechanisms-without-game-rules.md)). Removing a body from `World`, or handles that stay valid: Demo's `Scene` keeps movers first and rebuilds the world on every terrain change. Sleeping bodies: Demo makes a dormant agent a fixed obstacle for one step, and Dotio freezes enemies in its own physics. A route follower that keeps its route, its replan timer and its arrival: Demo holds two, Dotio and i4sim one each. Contact events from `World`: i4sim counts the start of a contact itself. Rotated obstacles in reciprocal avoidance: Demo covers a rotated box with circles. `steer` combined with `avoid_collisions`: Demo and i4sim each join them. `Navigation`'s index cell derived from its resolution: i4sim scales its coordinates by hand because the cell is fixed at 4.
  Next step: body removal, before Demo's `Scene` is split. Depends on: the foundation in *Now*, then Lab's phases.
- **Mechanisms of one application** · simulation, view, runtime, with Lab · added 2026-11-29
  Rule-free code with one user moves in the phase that splits its application ([ADR 0019](decisions/0019-mechanisms-without-game-rules.md)), made general first: i4sim's sweep over overlapping boxes, its cached border query, the clip of a box move that keeps a gap, the route refinement for a rectangular footprint and the nearest point where a footprint fits; Demo's chunk cache and its drawing of any `Body`; Dotio's raster and planner kept in step. The capture tool's software canvas is a video compositor, no engine topic, and stays in Lab.
  Depends on: Lab's phase for each application. Where: [design](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-29-code-structure.md#problem).
- **Split the engine's large classes** · runtime, simulation, with Lab · added 2026-11-29
  The last phase of the code structure work, after Lab's phases (*Split Dotio's classes* to *Split i4sim's classes* in [Lab's roadmap](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/roadmap.md#later)), from a survey on 2026-11-29: `Runtime::Impl` in `src/runtime/runtime.cpp` holds the window, the key map, the batched renderer, texture upload, frame read-back and frame pacing in about 27 fields; `World::step` in `src/simulation/physics.cpp` is 144 lines with five lambdas for force integration, the continuous event loop and six correction passes; `kinetra/runtime/debug_view.h` bundles the debug menu, the debug shapes and the frame-time graph in one header. Each split keeps every result as it is; a public header may be split or renamed, with Lab following in the same stack ([ADR 0019](decisions/0019-mechanisms-without-game-rules.md)).
  Next step: after Lab's phases, a design for the split of `Runtime::Impl` into window, renderer and frame pacer. Depends on: Lab's phases, which come first.

## Ideas

Wishes of the user, not yet agreed or shaped. Each needs a design session (`grilling`) before it moves up.

- **Android runtime** · runtime, build, with Lab · added 2026-11-21
  Run the runtime, and so Kinetra-Lab, on Android. SDL2 supports Android, but the runtime asks for an OpenGL 3.3 core context with `#version 330 core` shaders (`src/runtime/runtime.cpp`), which Android does not offer: it needs an OpenGL ES 3.0 path. Touch has to map onto Kinetra's input types, and the build needs the NDK and a Gradle wrapper.
  Open questions: which devices, whether an emulator in CI is enough, and whether the overlays work with touch. Today Kinetra supports Linux, and Lab also builds for Windows; nothing may imply Android support before it is tested.
- **3D rendering** · runtime, view, with Lab · added 2026-11-21
  Kinetra is a 2D engine, by its identity in [AGENTS.md](../AGENTS.md#identity-and-scope) and the history in [ADR 0001](decisions/0001-independent-2d-foundation.md). 3D rendering needs a depth buffer, meshes, a perspective camera and lighting shaders next to the 2D renderer. This changes a boundary, so it needs an ADR.
  Open questions: only 3D rendering of the existing simulation, or 3D math and physics too; a separate module next to 2D or one renderer for both; own math or a library such as glm. Motivated by the Lab idea of a 3D Skatepark lab.
- **Documentation as a site** · docs, with Lab · added 2026-11-21
  The user asked whether the docs could move to the GitHub wiki. A move would lose what the docs get from living next to the code; a site generated from `docs/` (wiki or Pages) could mirror them. Assessment in Lab's idea of the same name.
