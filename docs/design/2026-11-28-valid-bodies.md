# i4sim hotspot 14: valid bodies and steering diagnostics on demand

Status: implemented · Branch: `perf/valid-bodies`, Kinetra-Lab `perf/i4sim-valid-bodies` · Related: [roadmap: speed up shared simulation paths](../roadmap.md#next), [Lab's roadmap: i4sim toward a million ticks per second](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/roadmap.md#next), [hotspot 12](2026-11-28-i4sim-hotspot-12.md), [Lab's hotspot 13](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-28-i4sim-hotspot-13.md), [shared steering force diagnostics](../roadmap.md#later)

The next step of Lab's roadmap item after hotspot 13, picked up on 2026-11-28 with the user's three decisions below. Steering validated the same bodies several times a tick, and i4sim computed all of priority steering for every mover while it used only its collision force, outside the Original profile. Kinetra gets a `ValidBody`, steering overloads that take it, and `overlap_recovery()`; Lab validates each body once a tick and computes the other forces only while a view shows them. 11–13% fewer i4sim instructions, every result unchanged.

## Table of contents

- [Problem](#problem)
- [Goals and non-goals](#goals-and-non-goals)
- [Decisions](#decisions)
- [Design](#design)
- [Affected areas](#affected-areas)
- [Test plan](#test-plan)
- [Review](#review)
- [Verification](#verification)
- [Pull request](#pull-request)
- [Open points](#open-points)

[Directory guide](README.md) · [Project overview](../../README.md) · [Documentation index](../README.md)

## Problem

Profiled with callgrind on 2026-11-28 on Lab `5595bd2` (hotspot 13, Kinetra-Lab#172) with Kinetra `09a02ab`, Lab's `headless` preset (GCC 13.3, `-O3`) with `-g`: `kinetra_i4sim --blueprint labs/i4sim/blueprints/3840x2400.json --ticks 40000 --seed 42`, 2,034 million instructions.

| Where | Share | Why |
| --- | --- | --- |
| `kinetra::validate(Body)` | 10.8% self, 74 instructions a call | 3 million calls in 40,000 ticks: the stall detector validates each of the 25 movers every tick (3.6%), and for each of about six moving movers a tick `priority_steer()` and `steer()` each validate the mover and its about 2.5 neighbors (3.1% each), and `constrain_borders()` the mover once more (0.9%) ([priority_steering.cpp](../../src/simulation/priority_steering.cpp), [steering.cpp](../../src/simulation/steering.cpp)) |
| `kinetra::priority_steer` | 12.7% with what it calls | Under every profile but Original, Lab replaces its acceleration and border force, and only its `collision` force moves a mover. Its predictive, seek and border forces are diagnostics: Lab's FORCES layer draws them and its inspector lists them ([Lab's motion_step.cpp](https://github.com/SMB-M87/Kinetra-Lab/blob/main/labs/i4sim/src/simulation/motion_step.cpp)) |

## Goals and non-goals

Goals: fewer instructions and faster headless i4sim runs on `test-environment`, `3840x2400` and `8640x4800`; every result unchanged: the summaries, the motion benchmark's columns but the times, and the golden and characterization tests of Demo, Dotio and i4sim; the diagnostic forces unchanged wherever a view shows them; every input accepted and rejected as before.

Non-goals: the stall detector's validation of every mover, whose bodies change after steering, so nothing validated them already ([open points](#open-points)); the shared arrow geometry and solver coverage of the *Shared steering force diagnostics* item; a fixed figure.

## Decisions

| Decision | Choice | Why |
| --- | --- | --- |
| When i4sim computes the diagnostic forces | Only while a view shows them: in Debug Mode, which draws the FORCES layer, and while a mover is selected, whose inspector lists them | Settled with the user on 2026-11-28, of three options (also: always in the app and never headless; always, as before). A headless run and the app outside both views skip them; the run is the same either way |
| Shape of the validated bodies | A type, `kinetra::ValidBody`, that only validation makes, with overloads of `steer()`, `priority_steer()` and `constrain_borders()` that take it | Settled with the user on 2026-11-28, of three options (also: unchecked overloads; the author's choice). The type keeps the guarantee: a caller cannot pass an unvalidated body to a function that skips the check. The existing overloads stay, so Demo, Dotio and every other caller compile and behave as before |
| A moved `ValidBody` | Copies | A moved-from polygon would have no vertices, which `validate()` rejects; declaring only the copy operations makes a move copy, so every `ValidBody` stays valid |
| The collision force alone | `overlap_recovery(const ValidBody &, std::span<const ValidBody>)`, sharing one helper with `priority_steer()` | The force is the sum, in the neighbors' order, of a push per penetrated neighbor; one helper adds the same terms in the same order in both, so the two agree bit for bit. A `Body` overload would only validate first, which no caller needs now |
| When i4sim validates a neighbor | Once a tick, when a snapshot body first becomes someone's neighbor | Validating all 25 snapshot bodies would validate parked movers that no moving mover meets; the lazy cache validates at most the bodies steering reads |
| Repository of the design document | Kinetra | The public API is Kinetra's; Lab links this document |
| Exact or approximate | Exact | Every function returns and throws for every valid input what it did, and the diagnostics only observe |

## Design

1. **`kinetra::ValidBody`** ([physics.h](../../include/kinetra/simulation/physics.h)): holds a `Body` that its constructor validates, throwing as `validate()` does, and offers it read-only through `body()` and an implicit conversion to `const Body &`. Copies keep the guarantee; a move copies.
2. **Steering overloads** ([steering.h](../../include/kinetra/simulation/steering.h)): `steer()`, `priority_steer()` and `constrain_borders()` take a `ValidBody` agent and a `std::span<const ValidBody>` of neighbors. Each existing overload validates its agent and calls the same implementation, now a function template that validates each neighbor only for plain bodies; the `ValidBody` overloads call it directly. Settings, targets and shapes are checked in the same order as before, with the same messages.
3. **`overlap_recovery()`**: the push out of every neighbor the agent penetrates, from the helper that `priority_steer()` adds to its `collision` force; it rejects an agent or neighbor that is not an unrotated box, as priority steering does.
4. **Lab: valid bodies.** `MotionStep` validates each snapshot body the first time a tick makes it a neighbor and keeps the `ValidBody` for the rest of the tick; a mover's neighbors are `ValidBody` copies, and the mover itself is validated once for its steering calls. The experimental RVO profile's `tangent_steer()` takes plain bodies, copied from the neighbors.
5. **Lab: diagnostics on demand.** `Simulation::diagnose_forces(bool)`, off for a new simulation, decides whether steering computes `priority_steer()` for every profile, as before, or, outside Original, `overlap_recovery()` alone, leaving the seek and predictive forces zero (Reciprocal still sets both, which it steers by). `FactoryController` turns it on before each frame's ticks in Debug Mode or while a mover is selected. Turned on, the forces fill from the next tick.

## Affected areas

Kinetra: `include/kinetra/simulation/physics.h`, `include/kinetra/simulation/steering.h`, `src/simulation/steering.cpp`, `src/simulation/priority_steering.cpp`, `tests/weighted_navigation_tests.cpp`, `src/simulation/README.md`, `docs/engine/navigation.md`, `docs/engine/math-physics.md`, `docs/roadmap.md`, this document and the index. Public API: one class and four functions added; nothing removed or changed.

Kinetra-Lab: `labs/i4sim/include/i4sim/simulation/simulation.h` (`diagnose_forces`, `diagnosing_forces`, the contract of `Mover::forces`), `labs/i4sim/src/simulation/simulation.cpp`, `labs/i4sim/include/i4sim/simulation/detail/simulation_core.h`, `labs/i4sim/include/i4sim/simulation/detail/motion_step.h`, `labs/i4sim/src/simulation/motion_step.cpp`, `labs/i4sim/src/controller.cpp`, `labs/i4sim/tests/simulation_tests.cpp`, `labs/i4sim/tests/controller_tests.cpp`, `labs/i4sim/tests/presentation_tests.cpp`, `labs/i4sim/README.md`, `labs/i4sim/tests/README.md`, `docs/performance.md`, `docs/roadmap.md`, the `external/Kinetra` pointer.

## Test plan

| Behavior | Test | Level |
| --- | --- | --- |
| A `ValidBody` is exactly what `validate()` accepts, and copies, moves and assignments keep a polygon's vertices | New: *a valid body is one that validate() accepts, and stays valid when copied or moved* | Targeted |
| The `ValidBody` overloads give every force of `priority_steer()`, `steer()` with rectangular clearance and separation, and `constrain_borders()` bit for bit as the `Body` overloads, over 800 random scenes near two walls, whole-number ones edge to edge; the same exceptions for settings, targets and shapes | New: *steering valid bodies gives what steering the bodies gives* | Targeted |
| `overlap_recovery()` is `priority_steer()`'s `collision` over 1,000 random scenes, coincident centers among them; it rejects rotated agents and neighbors | New: *overlap recovery is priority steering's collision force* | Targeted |
| The diagnostics change no run under any profile: every body, collision, border and acceleration force equal tick for tick, on the test environment's workload and on a moving mover that starts inside a parked one, with SAFETY STOP off; without them Improved and RVO leave seek and predictive zero | New in Lab: *steering diagnostics only observe, under every steering profile*. It fails when the collision force is left out (`same` and the contact counts) and when the diagnostics are always on (`hidden`) | Targeted |
| The controller turns the diagnostics on in Debug Mode and with a selected mover, and off otherwise | New in Lab: *the forces are diagnosed in debug mode and while a mover is selected* | Targeted |
| The FORCES layer draws a seek arrow under the movers it crosses | Lab's graphics case, which now turns the diagnostics on, as a session does | Full (CI) |
| Whole runs unchanged | `kinetra_i4sim --output` on five floors, seeds 42 and 7, against Kinetra-Lab#171's head: `summary.json` byte-identical; `kinetra_i4sim_motion_benchmark --ticks 50000` in twelve modes, four with contacts: every column but the times equal | Targeted |
| Demo, Dotio and Kinetra unchanged | Kinetra's `ctest`; Lab's Demo and Dotio suites, the Demo crowd characterization included | Full |
| Fewer instructions per step | callgrind on `3840x2400` (40,000 ticks), `8640x4800` (5,000) and `test-environment` (100,000), seed 42 | Targeted |

## Review

The author's review of both diffs, 2026-11-28:

- **The refactor of steering is exact.** The templates keep every statement and its order; only `validate()` of a neighbor became conditional, and the `Body` overloads still validate the agent first, so settings, targets and shapes are checked in the same order with the same messages. `overlap_push()` holds the expressions the loop held; returning an `optional` adds exactly the terms the loop added, a zero push included. The random-scene cases compare every force bit for bit with `==`.
- **A `ValidBody` stays valid.** It has no mutable access, its copies copy a valid body, and a move copies, so no moved-from polygon without vertices exists. Its implicit conversion to `const Body &` lets it pass to every function that takes a body, and it does not make a call ambiguous: a plain `Body` never converts to a `ValidBody`, whose constructor is explicit.
- **Lab's lazy validation.** The snapshot is built at the start of `MotionStep::run` and not changed afterwards, and the cache is cleared there, so each `ValidBody` holds the snapshot body steering read before. The agent is `m.body`, which steering does not change before its three calls.
- **Which forces move a mover.** Original moves by priority steering's acceleration and keeps it in every case. Improved and RVO replace its acceleration and border force; Reciprocal replaces its acceleration and sets seek and predictive itself; all three read its collision force, which `overlap_recovery()` gives bit for bit, and SAFETY STOP and the avoidance-limit counter read only collision and border. The new Lab case and the twelve benchmark modes confirm it.
- **Enabling the diagnostics shows them one tick later.** The controller turns them on in the frame that enters Debug Mode or selects a mover, before that frame's ticks; a paused factory shows zero seek and predictive forces until it ticks. Recorded under *Open points*.
- **Media.** The i4sim captures run under Reciprocal in Debug Mode, which sets every force they draw, and the controller turns the diagnostics on long before the frames are taken: no capture changes.

## Verification

On 2026-11-28, cloud machine with four cores, GCC 13.3:

- Kinetra: `ctest --preset dev -LE graphics` 389 of 389, with `KINETRA_WARNINGS`, no warnings; the three new cases among them.
- Kinetra-Lab, against #171's head `c1adc81`, whose tree Lab `main` holds: after each Lab step the ten summaries (five floors, seeds 42 and 7) byte-identical; after step 2 `kinetra_i4sim_motion_benchmark --ticks 50000` in twelve modes, four with `--no-safety-stop` (up to 773 contact ticks per run), equal but for the times.
- Kinetra-Lab: `ctest --preset dev -R '^kinetra_i4sim'` 206 of 206, `labs/i4sim` warnings as errors; `ctest --preset headless -LE graphics` 369 of 369, Demo's and Dotio's suites and the Demo crowd characterization included; in the `graphics` preset on software OpenGL `kinetra_i4sim_graphics` 12 of 12 and `kinetra_smoke:i4sim` 2 of 2.
- Mutations: the Lab diagnostics case fails when the collision force is left out (`same`, and the collision and contact counts differ) and when the diagnostics are always on (`hidden`, for Improved and RVO).
- Instructions (millions), Lab's `headless` preset with `-g`, seed 42:

  | Run | Kinetra-Lab#172 | Valid bodies | Diagnostics on demand | In all |
  | --- | --- | --- | --- | --- |
  | `3840x2400`, 40,000 ticks | 2,034 | 1,996 | 1,819 | −10.6% |
  | `8640x4800`, 5,000 ticks | 1,328 | 1,267 | 1,158 | −12.8% |
  | `test-environment`, 100,000 ticks | 1,953 | 1,901 | 1,721 | −11.9% |

- Ticks per second, Kinetra-Lab#172 and this branch interleaved on one pinned core (`taskset -c 2`), seven runs each, medians, on a machine that varied by up to 40% between runs in this session: `kinetra_i4sim --ticks 1000000 --seed 42` on `test-environment` 625,000 → 638,300, on `3840x2400` 201,800 → 223,800; `--ticks 200000` on `8640x4800` 16,360 → 19,270. The instruction counts are the steadier measure.
- `clang-format`, `check_docs.py`, `check_copies.py` in both repositories.

## Pull request

**perf(simulation): ValidBody, steering without repeated validation, and overlap_recovery()**, `perf/valid-bodies` → `main`.

### Summary

i4sim hotspot 14, the next step of Kinetra-Lab's *i4sim toward a million ticks per second*. `kinetra::ValidBody` holds a body that `validate()` accepted; `steer()`, `priority_steer()` and `constrain_borders()` get overloads that take it without validating it again, and `overlap_recovery()` returns priority steering's collision force alone. Kinetra-Lab uses them to validate each steering body once a tick and to compute priority steering's other forces only while a view shows them: 11–13% fewer i4sim instructions, every result unchanged.

### Changes

- `physics.h`: `ValidBody`, which only validation makes and which a move copies.
- `steering.h`, `steering.cpp`, `priority_steering.cpp`: the `ValidBody` overloads and `overlap_recovery()`; the existing overloads validate and call the same implementation, now templates that validate neighbors only for plain bodies.
- `tests/weighted_navigation_tests.cpp`: three cases.
- `src/simulation/README.md`, `docs/engine/navigation.md`, `docs/engine/math-physics.md`, `docs/roadmap.md`, this design document and the index.

### Design

This document; the user settled the API's shape and when i4sim computes the diagnostics (*Decisions*).

### Verification

- `ctest --preset dev -LE graphics`: 389 of 389, no warnings.
- The new cases compare every force of the `ValidBody` overloads and `overlap_recovery()` with the `Body` overloads bit for bit over 1,800 random scenes.
- In Kinetra-Lab: summaries byte-identical on five floors and two seeds, the motion benchmark equal in twelve modes, Lab's suites green; callgrind `3840x2400` 2,034 → 1,819 million instructions, `8640x4800` 1,328 → 1,158, `test-environment` 1,953 → 1,721 (*Verification*).

### Review notes

See *Review*: the refactor keeps every check and its order, a `ValidBody` cannot become invalid, and which forces move a mover under each profile.

### Dependencies and merge order

Merges first, with a merge commit. Kinetra-Lab's pull request records this branch's commit and merges after it, then after Kinetra-Lab#172, which it stacks on.

### Follow-up

The stall detector's validation of every mover leads `validate` now ([open points](#open-points)).

## Open points

- After hotspot 14, on `3840x2400`: `kinetra::validate` 6.9% self, of which 4.1% is the stall detector's validation of every mover every tick; contacts move the bodies after steering, so nothing has validated them by then. A `ValidBody` in `StallMover`, or a stall observation that takes the bodies the next tick's snapshot validates, would remove most of it; both change the detector's API. `steer` is 10.6% with what it calls and `SpatialGrid::query` 8.5%, mostly from Lab's `surroundings`. In Lab: contact resolution 14.6% with what it calls, production 13.3% with routing, the stall observation 11.7% with the engine's detector.
- Enabling i4sim's diagnostics shows the seek and predictive forces from the next tick: a paused factory that enters Debug Mode, or whose mover is selected outside it, shows them as zero until it ticks.
- `tangent_steer()` has no `ValidBody` overload; Lab copies the neighbors into plain bodies for the experimental RVO profile.
