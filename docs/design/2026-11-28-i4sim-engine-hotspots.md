# Engine hotspots of a long i4sim run

Status: implemented · Branch: `refactor/i4sim-engine-hotspots`, Kinetra-Lab `ccr-87bfb528-e0za3m` · Related: [roadmap: speed up shared simulation paths](../roadmap.md#next), [Lab's roadmap: i4sim toward a million ticks per second](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/roadmap.md#next), [i4sim at 100,000 ticks per second](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-28-i4sim-100k-ticks.md#open-points), [engine hotspots of 2026-11-24](2026-11-24-engine-hotspots.md)

After Lab's hotspot 9, the engine's shares led a headless i4sim run: the stall detector's footprints, `SpatialGrid`'s cells and queries, and validation of the same bodies again and again. Five exact changes in Kinetra and one in Lab make a million ticks 23% to 35% faster on the bundled floors, with every result unchanged. The user chose this scope on 2026-11-28: the engine with Lab, and as much as exact changes give, without a fixed figure.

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

Profiled with callgrind on 2026-11-28, Kinetra `759534d`, Lab `2f8f94e`, `release` preset: `kinetra_i4sim --blueprint labs/i4sim/blueprints/3840x2400.json --ticks 40000 --seed 42`, which runs at about 157,000 ticks per second there (instructions, self, with what they call where it matters).

| Where | Share | Why |
| --- | --- | --- |
| `StallDetector::observe` | 13% with what it calls; `legs_of` 7.8% | Every step computes every mover's footprint and leg ([stall_detector.cpp](../../src/simulation/stall_detector.cpp)), while only `diagnose()` reads them, when an episode starts |
| `kinetra::validate(Body)` | 13% | 4.8 million calls in 40,000 ticks: `steer()` validates every obstacle in both of its loops, `priority_steer()` validates the agent again through `constrain_borders()`, Lab's contact resolution calls `collide()` for every near border, and the stall detector validates every mover |
| `SpatialGrid::query`, `cells`, `index_dense` | 9.2%, 6.6%, 3.8% | Four double divisions per box and query; each query visits its cells, finds each box in the first of them and sorts; i4sim's mover grid of 25 boxes is rebuilt into a dense array every tick |
| `MotionStep::resolve_contacts` (Lab) | 9.7% | With SAFETY STOP on, no mover touches a border, yet every border near a mover goes through `collide()` |

## Goals and non-goals

Goals: faster headless i4sim runs on `test-environment`, `3840x2400` and `8640x4800`, measured as the median of interleaved runs against `main`; every result unchanged: the summaries, the motion benchmark's columns but the times, and the golden and characterization tests of Demo, Dotio and i4sim.

Non-goals: a fixed figure (the user's choice); validation in a public function the caller relies on, such as `collide()` or the stall detector's; Lab's pair loop in contact resolution, which is now its largest share; the open choice of when to compute `priority_steer`'s diagnostic forces.

## Decisions

| Decision | Choice | Why |
| --- | --- | --- |
| Scope | Kinetra and Lab | The user's choice of 2026-11-28, from engine and Lab, or Lab alone. The engine's shares were the largest |
| Target | As much as exact changes give, no figure | The user's choice of 2026-11-28, from that, 200,000 ticks per second on `3840x2400`, or a million on `test-environment` |
| Exact or approximate | Exact | Every change keeps what a function returns and throws for every input, so no golden line or summary needs a new baseline |
| Design document | One, here, linked from Lab | Five of the six changes are in Kinetra ([rule](../../AGENTS.md#development-cycle)) |
| Cells by a product with the reciprocal | Yes, with the limits checked on the division's cells | Both are monotonic, so a box and a query that overlap share a cell; near a limit the division's cells are computed for the check only, so the same areas are rejected and every box and query keeps the product's cells, which keeps them consistent |
| When a query tests every box | At most four boxes per cell of the query, and always for a grid of at most 32 boxes, which keeps no cells | Measured: four boxes per cell was 2–5% faster than sixteen on `3840x2400` and `8640x4800`; a grid of 32 boxes or fewer is tested in about as many comparisons as a query visits cells |
| Skipping `collide()` in Lab | Only for two unrotated boxes, by the expressions `priority_steer()` uses | For such boxes `collide()` computes each axis's overlap the same way and its penetration is the smaller one, so a pair with one overlap at or below zero cannot penetrate; any other pair still goes through `collide()` |

## Design

1. **Stall legs on demand.** `StallDetector::observe` computes the legs when the first episode of the step starts, and not at all in a step without one ([stall_detector.cpp](../../src/simulation/stall_detector.cpp)).
2. **Cells without a division.** `SpatialGrid` keeps the reciprocal of its cell size and multiplies by it. Within one cell of a limit (±10^9 cell coordinates, 100,000 cells per area, counted with two more cells on each axis), it computes the division's cells for the check. A rebuild computes the ranges into a spare buffer, kept across rebuilds, and swaps it in, so a rejected box still leaves the index as it was.
3. **Each steering input validated once.** `steer()`'s avoidance loop relies on the separation loop, which validates every obstacle before it. `priority_steer()` calls the border constraint after its own checks, which cover the agent and every setting `constrain_borders()` checks; it still rejects a nonfinite acceleration with the same message.
4. **Small grids tested box by box.** When the query's cells, clamped to the occupied ones, number at least a quarter of the boxes, `query()` tests every box in index order: the result is sorted and unique without visits or a sort.
5. **No cells for a few boxes.** A grid of at most 32 boxes stores no cells; every query tests every box. The storage becomes an explicit state, `none`, `dense` or `hashed`, in place of the `dense_` flag.
6. **Lab: contacts skip boxes that are apart.** `MotionStep::resolve_contacts` skips `collide()` for a mover pair and a near border whose unrotated boxes do not overlap on both axes ([Lab's motion_step.cpp](https://github.com/SMB-M87/Kinetra-Lab/blob/main/labs/i4sim/src/simulation/motion_step.cpp)).

## Affected areas

Kinetra: `include/kinetra/simulation/spatial_grid.h` (private members only), `src/simulation/spatial_grid.cpp`, `src/simulation/stall_detector.cpp`, `src/simulation/steering.cpp`, `src/simulation/priority_steering.cpp`, `tests/simulation_tests.cpp`, `docs/roadmap.md`, this document and the index. No public contract changes.

Lab: `labs/i4sim/src/simulation/motion_step.cpp`, the `external/Kinetra` pointer, `docs/performance.md`, `docs/roadmap.md`.

## Test plan

| Behavior | Test | Level |
| --- | --- | --- |
| Queries over boxes and points on the cell edges of cell sizes with an inexact reciprocal match an exhaustive search | New: *a spatial grid finds boxes that touch on a cell edge* | Targeted |
| The same areas are rejected at the limits: 100,000 cells accepted, 100,001 rejected, a cell coordinate of 10^9 accepted and the next float beyond it rejected on either side | New: *a spatial query is checked against its limits on whole cells* | Targeted |
| Both ways of a query, and the switch between no cells, dense and hashed cells on one grid, give the indices of an exhaustive search | New: *a spatial grid gives the same indices over few boxes and over many*, over 3, 32, 33 and 400 boxes and back | Targeted |
| The cell path keeps its tests ([lesson of #50](../wiki/Review-lessons.md)) | The existing grid tests: their areas are the boxes, so with 400 boxes they still visit cells, dense and hashed, with moving boxes | Targeted |
| Stall episodes and their evidence unchanged | `kinetra_stall_detector_tests`, Lab's i4sim tests | Targeted |
| Steering and its invalid input unchanged | `kinetra_tests`, `kinetra_navigation_tests` | Targeted |
| Whole runs unchanged | `kinetra_i4sim --output` on `test-environment`, `1680x960+`, `3840x2400`, `4320x2400` (200,000 ticks) and `8640x4800` (30,000 ticks), seeds 42 and 7, against `main` after every step: `summary.json` byte-identical | Targeted |
| The benchmark's results unchanged, contacts included | `kinetra_i4sim_motion_benchmark --ticks 50000` in ten modes against `main`: every column but `elapsed_ms` and `ticks_per_second` equal | Targeted |
| Demo, Dotio and i4sim goldens unchanged; Demo's speed, which shares the grid and `steer()` | Lab's `ctest`; Demo's dense-crowd soak timed against `main` | Full |
| The speed | `kinetra_i4sim --ticks 1000000 --seed 42` on `test-environment` and `3840x2400`, `--ticks 200000` on `8640x4800`, `main` and the branch interleaved, the median of three | Targeted |

## Review

Self-review of the diff:

| Finding | Resolution |
| --- | --- |
| A first version of the limit check computed the division's cells near a limit and used them for the box, while other boxes and queries kept the product's cells. A point box on a cell edge could then fall into another cell than a query on the same point, and be missed | The division's cells are only checked; every box and query keeps the product's cells (*Decisions*) |
| The margin of one cell per edge did not cover the cell count: two cells more on one axis of a long, thin area can triple its count | The count is checked with two more cells on each axis |
| The edge test does not fail for a mutant that takes the low corners by division and the high ones by the product: for float coordinates the two agree on every value tried, 4 million random ones among them | The exactness rests on monotonicity, not on the test; the test guards the edges of cell sizes with an inexact reciprocal. Recorded under *Verification* |
| The new query path took over the existing tests' large areas | Their areas equal to the boxes still visit cells, dense and hashed, with moving boxes; the new test switches one grid between all three storages |

## Verification

On 2026-11-28, cloud machine with four cores, GCC 13.3, `release` preset unless stated:

- After every step: the ten summaries byte-identical to `main`'s.
- `kinetra_i4sim_motion_benchmark --ticks 50000`, `main` and the branch, in ten modes: default; `--predictive-passing`; `--recovery`; `--profile reciprocal` with parking, junction and corridor traffic; `--profile rvo`; `--profile original`; `--make-way --departure-check --right-of-way`; `--no-safety-stop`, also with `--profile reciprocal` and `--profile original`, which have contacts (`8640x4800`: 384 and 726). Every column but the times equal.
- Kinetra `ctest --preset headless`: 324 of 324. Lab `ctest --preset release -LE graphics`: 415 of 415. Lab `ctest --preset dev -LE soak -R '^kinetra_(i4sim|demo|dotio|lab)'` after building the logic tests: 363 of 370; the other seven run the `kinetra_demo` and `kinetra_dotio` executables and the Dotio benchmark, which that build left out, and passed in the `release` run.
- Demo, which uses `World`'s grid, its own neighbor grid and `steer()`: its three dense-crowd soak cases (`kinetra_demo_crowd_tests -tc='a dense crowd*'`), `main` and the branch interleaved, three runs each: 31.5 s and 31.8 s, medians, unchanged within the machine's variation.
- New tests: *a spatial grid gives the same indices over few boxes and over many* fails 3 of 409 assertions with a scan that skips index 0; *a spatial query is checked against its limits on whole cells* fails with the limit check removed. *A spatial grid finds boxes that touch on a cell edge* passes with a mutant that takes the low corners by division, see *Review*.
- Per step, interleaved with the step before, medians of five or seven runs of 300,000 ticks (the machine's rate varied by up to 10% between runs): `3840x2400` stall legs +9%, cells +4.5%, validation +4.9%, Lab's contacts +4.1%, box-by-box queries +3.0% (`test-environment` +7.8%, `8640x4800` at 20,000 ticks +6.2%); no cells for a few boxes −0.9% to +10.5% between floors and series, with 3.7% fewer instructions.
- The speed, `main` and the branch interleaved, three runs each, medians: `test-environment` from 462,000 to 623,000 ticks per second (+35%), `3840x2400` from 156,000 to 191,000 (+23%), `8640x4800` at 200,000 ticks from 14,000 to 15,200 (+9%). Instructions on `3840x2400`: 3.65 to 2.98 billion in 40,000 ticks (−18%).
- `clang-format`, `check_docs.py`, `check_copies.py`.

## Pull request

**refactor(simulation): engine hotspots of a long i4sim run**, `refactor/i4sim-engine-hotspots` → `main`. Merges before Kinetra-Lab's pull request, with a merge commit.

Summary: five exact engine changes from a profile of a long i4sim run, with one in Lab: the stall detector computes its legs only for a new episode, `SpatialGrid` finds cells without a division, tests every box of a small grid and keeps no cells for a few boxes, and steering validates each input once. A million ticks run 23–35% faster on Lab's floors; every result is unchanged.

## Open points

- On `3840x2400` the largest shares now are Lab's pair loop in contact resolution (12%), `kinetra::validate` (10%, mostly the stall detector's, `priority_steer()`'s and `steer()`'s of their inputs), and `SpatialGrid::query` and `cells` (9% and 8%).
- A validated span of bodies, checked once per tick and passed to steering and the stall detector, would remove most of the remaining validation; it is an API change.
