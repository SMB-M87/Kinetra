# i4sim hotspot 18: stall progress, and the movers only at an onset

Status: implemented · Branch: `perf/stall-progress`, with Kinetra-Lab `ccr-d77d12ca-kyd0cu` · Related: [roadmap: speed up shared simulation paths](../roadmap.md#next), [hotspot 16](2026-11-28-stall-valid-bodies.md), [Lab's hotspot 17](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-29-i4sim-hotspot-17.md), [Lab's performance page](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/performance.md#hotspots)

The next step of the roadmap item after Lab's hotspot 17, picked up on 2026-11-29 at the user's request: Lab hands the stall detector every mover's body, target and state every tick, while the detector reads only a mover's state, progress, destination and position until an episode starts. `StallDetector::observe()` gains an overload that takes `StallProgress`, those four, and asks the caller for the movers in full only in a step in which an episode starts. Lab fills the bodies and targets only then: 4.4–5.0% fewer i4sim instructions, every result unchanged.

## Table of contents

- [Problem](#problem)
- [Goals and non-goals](#goals-and-non-goals)
- [Decisions](#decisions)
- [Design](#design)
- [Affected areas](#affected-areas)
- [Test plan](#test-plan)
- [Verification](#verification)
- [Review](#review)
- [Pull request](#pull-request)
- [Open points](#open-points)

[Directory guide](README.md) · [Project overview](../../README.md) · [Documentation index](../README.md)

## Problem

Profiled with callgrind on 2026-11-29 on Lab `e774ded` (`main`, after hotspot 17) with Kinetra `5e6f651`, `headless` preset (GCC 13.3, `-O3`) with `-g`, seed 42: `kinetra_i4sim --blueprint labs/i4sim/blueprints/3840x2400.json --ticks 40000`, 1,592 million instructions; `8640x4800` for 5,000 ticks, 916 million; `labs/i4sim/tests/test-environment.json` for 100,000 ticks, 1,554 million.

| Where | Share | Why |
| --- | --- | --- |
| Lab's stall observation, `i4sim::detail::StallDetector::observe()`, with the engine's detector | 10.9% on `3840x2400` (173 million), 9.4% on `8640x4800`, 12.8% on `test-environment` | Every tick Lab fills a `StallMover` per mover: it moves the mover's `ValidBody` with `assign_valid()` (2.9%), takes the route's next point as the target and works out the state. The engine's `observe()` (4.6%) checks every target and destination (1.5%) and then reads of a mover only its state, progress count, destination and position, until an episode starts ([stall_detector.cpp](../../src/simulation/stall_detector.cpp)). Bodies and targets matter only to the diagnosis at an onset, which comes in a few steps of a run |
| A mover the detector does not watch | Part of the engine's 4.6% | A mover that is not observed or has no progress count resets its track to a new `Track` every step, although an unstarted track holds nothing a later step reads |

## Goals and non-goals

Goals: a caller of the stall detector passes per step only what the detector reads every step, and gives the movers in full only in a step in which an episode starts; the detector keeps its contract, its events and its diagnoses, and still throws before changing anything; fewer instructions in headless i4sim runs on `test-environment`, `3840x2400` and `8640x4800`; every result unchanged: Lab's summaries, the motion benchmark's columns but the times, the event logs, and i4sim's golden, pressure, contact, simulation and controller tests.

Non-goals: `RightOfWay::step()` and `pushing_neighbor()`, which take the movers in full and run only under RIGHT OF WAY; the diagnosis itself; the other engine shares, `steer`, `SpatialGrid::query` and `SpatialGrid::rebuild`.

## Decisions

| Decision | Choice | Why |
| --- | --- | --- |
| Repository of the design document | Kinetra | The interface change is the engine's; Lab's part is its use, which the Lab pull request links here |
| What a step passes for each mover | `StallProgress`: position, destination, progress count and state | All an observation reads: whether the mover is watched (state, count), whether its observation restarts (destination, count) and where it moved (position) |
| How the detector gets the movers in full | A `std::function` that returns them, called at most once a step, only when an episode starts | A second call after `observe()` would leave the detector between two steps, with episodes started but not diagnosed, and the caller could forget it. `WeightedGrid::search` takes `std::function` too |
| Whether the movers must match the progress | Yes: as many, and each with its progress entry's position, destination, count and state; otherwise `std::invalid_argument` | The diagnosis reads the bodies, targets and states of the movers; a check of what both give costs a pass over the movers in the few steps that start an episode, and turns a caller's mismatch into an error instead of a wrong diagnosis |
| Throw before changing anything | Kept: one pass over the progress checks it and finds whether an episode starts; only then the detector asks for the movers and checks them, before any track changes | The contract says so, and Kinetra's [review lesson from #68](../wiki/Review-lessons.md#code) asks every check that can throw to run before the first change. The check and the search share the pass: two passes, a first version, cost 1.3 million instructions more on `3840x2400` |
| A public `validate(settings, progress)` | No | The first version had one beside `validate(settings, movers)`; with the check inside the pass it would be a second copy of the rule, which no caller needs. `validate(settings, movers)` stays, for `RightOfWay` and the movers in full |
| The finiteness test of the pass | `finite()` per value, as elsewhere in the module | A test on the bits without a branch per value, as in `ValidBody::move_to()`, saved 1.9 million instructions on `3840x2400`, 0.13%: not worth a second form of the same test |
| The overload that takes `StallMover` | Kept: it validates the movers, takes their progress and observes them without the search, which it does not need | Tests and small callers that have the movers in full need not build both; it reuses a member buffer, so it allocates only when the span grows. The first version called the progress overload, which searched and checked the movers again (review) |
| A mover that is neither watched nor started | Left as it is, without a new `Track` | An unstarted track holds no episode, and the next step that watches it starts it afresh; what the reset wrote was never read |

## Design

1. **`StallProgress`.** The position, destination, progress count and state of a mover; `StallMovers`, the `std::function` that returns the movers in full.
2. **`observe(progress, settings, now, movers)`.** It checks the settings, then in one pass each mover's position, destination and state, and whether its episode starts in this step: it is watched, and its observation count reaches `threshold_steps` with this step (`Track::starts_episode()`, which a restarted observation counts as its first step). Only then it calls `movers()`, checks that the span matches the progress (`check_movers()`) and validates it with `validate(settings, movers)`. Then `advance()` observes as before; the onset's diagnosis takes the legs from the movers given.
3. **`observe(movers, settings, now)`.** Validates the movers, copies their progress into a member buffer and calls `advance()` with them: the movers are at hand, so it needs no search and no match. The tests compare the two overloads, whose paths differ in the search alone.
4. **Unwatched movers.** In `advance()` a mover that is not watched and whose track has not started is left out.
5. **Lab.** `i4sim::detail::StallDetector::observe()` fills a `StallProgress` per mover every tick, and the `StallMover` entries, with their bodies and targets, only when the engine asks.
6. **Guards.** An empty `StallMovers` is rejected with `std::invalid_argument`. Should `advance()` start an episode that the search did not find, it throws `std::logic_error` instead of reading past the empty span: the two decide by separate code, `Track::starts_episode()` and the loop.

## Affected areas

Kinetra: `include/kinetra/simulation/stall_detector.h`, `src/simulation/stall_detector.cpp`, `tests/stall_detector_tests.cpp`, `tests/consumer/main.cpp`, `tests/README.md`, `src/simulation/README.md`, `docs/engine/navigation.md`, `docs/roadmap.md`, this document and the design index. The public API gains `StallProgress`, `StallMovers` and an overload of `StallDetector::observe()`; nothing is removed, and the overload that takes `StallMover` behaves as before.

Lab: `labs/i4sim/include/i4sim/simulation/detail/stall_detector.h`, `labs/i4sim/src/simulation/stall_detector.cpp`, a comment each in `labs/i4sim/include/i4sim/simulation/detail/geometry.h` and `labs/i4sim/src/simulation/motion_step.cpp`, `docs/performance.md`, `docs/roadmap.md`, and the `external/Kinetra` pointer.

## Test plan

| Behavior | Test | Level |
| --- | --- | --- |
| The detector behaves as before for movers given in full | The fifteen existing cases of `kinetra_stall_detector_tests`, which take the overload with `StallMover`, now its progress and `advance()`; `kinetra_right_of_way_tests` | Targeted |
| The progress overload decides as the full one and asks for the movers only in a step in which an episode starts | New: *the progress overload asks for the movers only when an episode starts, as the full one decides*: four movers, a standing blocker among them, for 40 steps under thresholds of one and ten, with a new goal, a restarted count and state changes; events, diagnoses and episodes equal to the full overload's, and calls equal to the steps with an onset. Fails when the search misses a restart that starts an episode under a threshold of one (the detector's `std::logic_error`), when it asks every step (159 assertions), or when it ignores an active episode (139) | Targeted |
| Invalid progress, movers that do not match it, and a failing call change nothing | New: *progress, or movers that do not match it, throw before anything changes*: a nonfinite position or destination, an invalid state; movers one fewer or one more, with another position, destination, count or state, or a nonfinite target; a call that throws; an empty function; then a valid step starts both episodes, and a step without an onset never calls. Fails without the match check (9 assertions) | Targeted |
| A mover neither watched nor started is left out | The existing restart and threshold cases: with every unwatched mover left out, an episode no longer ends (2 assertions) | Targeted |
| An external consumer builds against the new overload | `tests/consumer` | Full |
| Whole runs unchanged | i4sim's golden, pressure, contact, simulation, controller and benchmark tests (`^kinetra_i4sim`) | Full |
| Summaries unchanged | `kinetra_i4sim --ticks N --seed S --output DIR` on `test-environment`, `1680x960+` and `3840x2400` (300,000 ticks), `4320x2400` (200,000) and `8640x4800` (30,000), seeds 42 and 7: `summary.json` byte-identical to Lab `main`'s | Targeted |
| Motion and events unchanged | `kinetra_i4sim_motion_benchmark --ticks 50000 --events DIR` in sixteen modes, four without SAFETY STOP and two with RIGHT OF WAY: every column but `elapsed_ms` and `ticks_per_second` equal to Lab `main`'s, and the 96 event logs byte-identical | Targeted |
| Fewer instructions | callgrind on `3840x2400` (40,000 ticks), `8640x4800` (5,000) and `test-environment` (100,000), seed 42 | Targeted |
| Ticks per second | `kinetra_i4sim --ticks 1000000 --seed 42` on `test-environment` and `3840x2400`, `--ticks 200000` on `8640x4800`, `main` and this step interleaved on one pinned core, seven runs each, the median | Targeted |

## Verification

On 2026-11-29, `headless` preset (Release, GCC 13.3), cloud machine with four cores, against Lab `e774ded` (`main`) with Kinetra `5e6f651`:

- Kinetra: the library and its tests built with `KINETRA_WARNINGS` in Release, no warnings; `ctest --preset headless` 337 of 337. The external consumer (`tests/consumer`, without graphics) builds and returns 0.
- Lab: the ten summaries (five floors, seeds 42 and 7) byte-identical to Lab `main`'s after every step; the motion benchmark in sixteen modes equal to Lab `main`'s but the times: 1,370 and 3,824 contacts in the two modes without SAFETY STOP that touch, 9 to 2,099 safety stops in the twelve with it; the 96 event logs byte-identical, with 13,873 `stall_started` events, whose diagnoses the provider's movers made, and 774 `right_of_way_granted`.
- Lab: `ctest --preset dev -R '^kinetra_i4sim'` 216 of 216, with the targets of the i4sim row built in `dev`, where warnings in `labs/i4sim` are errors: no warnings.
- Instructions (millions), seed 42:

  | Run | Lab `main` | Progress, two passes | One pass, on the bits | Final: one pass, `finite()` | In all |
  | --- | --- | --- | --- | --- | --- |
  | `3840x2400`, 40,000 ticks | 1,592 | 1,520 | 1,519 | 1,521 | −4.5% |
  | `8640x4800`, 5,000 ticks | 916 | 875 | 874 | 875 | −4.4% |
  | `test-environment`, 100,000 ticks | 1,554 | 1,478 | 1,475 | 1,477 | −5.0% |

  On `3840x2400` Lab's stall observation fell from 172.6 to 101.8 million instructions with the engine's detector (10.9% → 6.7%), Lab's own part from 99 to 29 million: `assign_valid()` and the target ran for every mover every tick and now in the ticks with an onset, 40 of 50,000 on that floor in the benchmark's default mode and 344 on `8640x4800`. The engine's detector stayed at about 72 million (4.6% → 4.8%): the pass and `advance()` read every mover, as the loop did. On `8640x4800` cachegrind counts 12.4 → 10.5 million D1 misses and 7.30 → 6.96 million mispredicted branches over the 5,000 ticks.
- Over a whole 200,000-tick run on `8640x4800` (cachegrind, seed 42) the instructions fell from 84.29 to 82.91 billion, −1.6%: the stall observation from 3.66 to 2.24 billion, every other function the same to the instruction. The 5,000 ticks above are the start of the run, before its congestion makes the other functions dearer.
- Ticks per second, `main` and the branch interleaved on one pinned core, seven runs each, on a machine whose rate varied by up to 50% between runs: `kinetra_i4sim --ticks 1000000 --seed 42` on `test-environment` 631,300 → 626,200 and on `3840x2400` 244,300 → 240,700 (`taskset -c 2`), medians of the paired ratios 1.00 and 1.005; a first round gave 1.10 and 1.01. On `8640x4800`, `--ticks 200000`, both rounds gave 0.91 and 0.93 (20,100 → 18,900), seven runs on another core 0.95, and both binaries built with functions, loops and jumps aligned to 64 bytes 0.97; fifteen pairs of `--ticks 100000` gave 0.995. A loss of 5–7% on that run would be 0.5 s, more than the whole stall observation costs in it, while the instructions, the simulated D1 misses and the mispredicted branches all fell and no other function changed: a cost of the code's layout or of the machine, not of the work this step removes. The instruction counts are the measure of this step; it claims no gain in time, and the timing on a quiet desktop is an open point.
- The new cases fail as the test plan says.
- `clang-format`, `check_docs.py` in both repositories, `check_copies.py`.

## Review

The author's review of both diffs, 2026-11-29:

- **The search decides as the loop.** `Track::starts_episode()` returns true exactly when `advance()` starts an episode for the mover: watched, and either restarted with a threshold of one, since a restart counts its step as the first, or not restarted, without an episode, and with the count reaching the threshold. A track beyond the last span is a new `Track`, which `advance()` makes of it. `advance()` reads the movers only at an onset, so a missed onset would read an empty span: the new case aborts when the restart branch is left out, and compares every event and episode of 80 steps with the full overload's.
- **Before anything changes.** The settings, then every position, destination and state, then the call for the movers, its match and `validate(settings, movers)` run before `advance()`, the first function that changes a track; the full overload validates its movers before it fills its buffer, which no caller sees. The new case shows that each rejection, and a call that throws, leaves the observation where it was.
- **Unwatched movers.** A track that has not started holds no episode, its observation count is zero, and the next step that watches the mover restarts it, as `restarts()` is true for an unstarted track; so the new `Track` that the old loop made of it every step was never read. With the skip widened to every unwatched mover, two existing cases fail.
- **Lab's input.** Lab's progress takes the same position, destination, count and state as its movers did, and the movers it gives at an onset take the bodies through `assign_valid()` and the route's next point as before, so the detector sees the same values; `check_movers()` holds them to the progress. One difference, after invalid input only: a nonfinite velocity or acceleration was rejected by the stall observation every tick through `assign_valid()`, and is now rejected there only at an onset; the steering snapshot still validates every moving mover's motion each tick, and a nonfinite position is still rejected every tick.
- **No allocation.** Lab's function captures two references, which `std::function` holds without allocating in libstdc++, and the full overload's captures one span; the progress buffer is a member, so a step allocates only when the span grows, and the events vector as before.
- **`/code-review` at medium effort** found no bug and eight points. Fixed: an empty `StallMovers` threw `std::bad_function_call`, now `std::invalid_argument`, with a check in the new case; a missed onset would have read past an empty span, now `std::logic_error`; a bad state in the progress named the movers; the full overload checked its movers twice and searched for onsets it did not need, now it calls `advance()`; two Lab comments, in `geometry.h` and `motion_step.cpp`, still said the stall observation assigns every body every tick; the consumer's exit codes were out of order. Kept, with the reason here: the motion that the stall observation no longer checks every tick (*Lab's input* above), and `std::function`, which holds Lab's two references without allocating and is the module's form for a callback; a function reference of its own would be a new abstraction for one caller. After the fixes the summaries, the sixteen modes, the 96 event logs and the instruction counts were measured again, unchanged.
- **Rejected variants.** Two passes, a check and then a search, cost 1.3 million instructions more on `3840x2400`; the finiteness on the bits saved 1.9 million, 0.13%, for a second form of the test; both are in *Decisions*.

## Pull request

**perf(simulation): hotspot 18, stall progress, and the movers only at an onset**, `perf/stall-progress` → `main`.

### Summary

The next step of *Speed up shared simulation paths in long headless runs*, after Lab's hotspot 17: `StallDetector::observe()` gains an overload that takes a `StallProgress` per mover, its position, goal, progress count and state, which is all a step reads until an episode starts, and a function that returns the movers in full, which it calls only in a step in which an episode starts, before it changes anything. The detector also leaves out the movers it neither watches nor has started. With Kinetra-Lab's use, i4sim runs 4.4–5.0% fewer instructions, every result unchanged.

### Changes

- `StallProgress` and `StallMovers`; `StallDetector::observe(progress, settings, now, movers)`: one pass checks the progress and finds whether an episode starts, then the movers are asked for, matched against the progress and validated; `advance()` observes as before.
- `StallDetector::observe(movers, settings, now)` validates its movers and observes them as before, without the search; an empty function is rejected, and an onset the search missed throws `std::logic_error`.
- Unwatched movers whose track has not started are left out of a step.
- Tests: two new cases in `kinetra_stall_detector_tests` (the progress overload against the full one under thresholds of one and ten, and every rejection and a failing call changing nothing); the external consumer calls the new overload.
- `docs/engine/navigation.md`, `docs/roadmap.md`, `tests/README.md`, `src/simulation/README.md`, this document and the design index.

### Verification

- Kinetra: built with `KINETRA_WARNINGS`, no warnings; `ctest --preset headless` 337 of 337; the external consumer builds and returns 0.
- Kinetra-Lab: ten summaries byte-identical to Lab `main`'s; the motion benchmark in sixteen modes equal but for the times, and its 96 event logs byte-identical, with 13,873 stall onsets; `ctest --preset dev -R '^kinetra_i4sim'` 216 of 216, no warnings.
- callgrind, seed 42: `3840x2400` 1,592 → 1,521 million instructions, `8640x4800` 916 → 875 (5,000 ticks; −1.6% over 200,000), `test-environment` 1,554 → 1,477.
- Ticks per second, interleaved on a pinned core: `test-environment` and `3840x2400` within the machine's variation (medians of the ratios 1.00–1.10 and 1.005–1.01); `8640x4800` 0.91–0.97 over 200,000 ticks and 0.995 over 100,000, while every other function ran the same instructions: no gain in time is claimed ([verification](#verification)).
- The new cases fail as the [test plan](#test-plan) says; `clang-format`, `check_docs.py` in both repositories, `check_copies.py`.

### Review notes

See [Review](#review): why the search finds the onsets that the loop makes, why every rejection comes before the first change, and what Lab's stall observation no longer checks every tick.

### Dependencies and merge order

Kinetra-Lab's pull request on `ccr-d77d12ca-kyd0cu` records this branch and uses the new overload; this pull request merges first, with a merge commit.

### Follow-up

The roadmap item returns to *Next*. A caller that named the movers the detector watches would let it skip the others ([open points](#open-points)).

## Open points

- After hotspot 18, on `3840x2400`: in Kinetra, `steer` 12.9% with what it calls, `SpatialGrid::query` 10.2%, `SpatialGrid::rebuild` 5.0% (19.3% on `8640x4800`), the stall detector 4.8%; in Lab, `surroundings` 20.2% with the query, contact resolution 14.6%, production 8.5% with routing (`WeightedGrid::path` 4.1%), and the stall observation 6.7% with the engine's detector.
- The detector still reads every mover every step, in its check-and-search pass and in `advance()`, about 70 instructions a mover on `3840x2400`. A caller that told it which movers it watches, the few with a progress count, would let it skip the others, at the price of another change of its interface.
- On this cloud machine `8640x4800` ran 3–9% slower over 200,000 ticks and as fast over 100,000, with fewer instructions, D1 misses and mispredicted branches and every function but the stall observation unchanged. A timing on a quiet desktop, with hardware counters, would tell a layout effect from a cost of this step.
