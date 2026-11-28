# i4sim hotspot 16: valid bodies for the stall detector

Status: implemented · Branch: `perf/stall-valid-bodies`, with Kinetra-Lab `ccr-2631fa8a-j80gp9` · Related: [roadmap: speed up shared simulation paths](../roadmap.md#next), [hotspot 14](2026-11-28-valid-bodies.md), [Lab's hotspot 15](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-28-i4sim-hotspot-15.md), [Lab's performance page](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/performance.md#hotspots)

The next step of the roadmap item after hotspot 14 and Lab's hotspot 15, picked up on 2026-11-28 at the user's request: the stall detector validated every mover's body every step, the largest engine share that hotspot 15 left. `StallMover` now holds a `ValidBody`, and `ValidBody::move_to()` moves one, checking only its motion. Lab moves last tick's bodies with it. 2.0–2.6% fewer instructions, every result unchanged.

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

Profiled with callgrind on 2026-11-28 on Lab `a196b46` (hotspot 15) with Kinetra `222eacd`, `headless` preset (GCC 13.3, `-O3`): `kinetra_i4sim --blueprint labs/i4sim/blueprints/3840x2400.json --ticks 40000 --seed 42`, 1,751 million instructions.

| Where | Share | Why |
| --- | --- | --- |
| `kinetra::validate(Body)` from `validate(StallObservation, movers)` | 4.2%, 74 million instructions for a million bodies | `StallDetector::observe()` validates every mover's body every step ([stall_detector.cpp](../../src/simulation/stall_detector.cpp)). Of a body it reads only the position every step, and the rest only when an episode starts. Steering's validation does not cover these bodies: contacts move them after it |

Leaving the validation to the caller saves nothing on its own: Lab would validate the same bodies. What changes from tick to tick is a mover's position, velocity and acceleration, and of these `validate()` asks only that they be finite.

## Goals and non-goals

Goals: the stall detector takes bodies that need no validation; a caller whose movers only move keeps them valid by checking their motion alone; fewer instructions and faster headless i4sim runs on `test-environment`, `3840x2400` and `8640x4800`; every result unchanged: Lab's summaries, the motion benchmark's columns but the times, and i4sim's golden, pressure, contact, simulation and controller tests.

Non-goals: a weaker contract (every body the detector reads is valid, as before); `RightOfWay`'s own logic, which takes the same movers; the target, destination and state checks, which a step still makes for every mover.

## Decisions

| Decision | Choice | Why |
| --- | --- | --- |
| How the detector gets bodies it need not validate | `StallMover::body` is a `ValidBody`, which a caller updates with `ValidBody::move_to(position, velocity, acceleration)` | Chosen by the user on 2026-11-28 over validating lazily inside the detector, which would have checked the rest of a body only in the steps that read it, a weaker contract. A `ValidBody` keeps every body valid by its type |
| `StallMover` default-constructible | Yes, through a default `ValidBody`: the default `Body`, which `validate()` accepts | Callers and tests build movers and resize their spans; a `ValidBody` without a default would make every one construct its body first |
| What `move_to()` checks | That the six components are finite, inline and on their bits, without a branch per component | All `validate()` asks of the position, velocity and acceleration; the other fields stay as they were, valid. Out of line, with a test per component, it cost about 40 instructions a body, most of what it saved. A test by arithmetic, the sum of the components times zero, was 5 million instructions cheaper on `3840x2400`, but inline in a public header it compiles with a consumer's flags, and under `-ffast-math` GCC folds it away (review) |
| When Lab moves a body instead of validating it | When every field but the motion has the same bits as the valid body it holds, and neither has vertices | Then the body it holds after the move is `from`, bit for bit. Bits, not values, as `-0` equals `0`; the eight floats from `half_extents` to `friction` are compared as one block, which a `static_assert` on their offsets guards. Any other body is validated in full |
| `validate(settings, movers)` without a branch per value | No | Measured: 2.5 million instructions fewer on `3840x2400`, 0.15%, for a second pass and a sum trick; not worth the code |
| Repository of the design document | Kinetra | The API change is the engine's; Lab's part is its use, which the Lab pull request links here |

## Design

1. **A default `ValidBody`, and `move_to()`.** `ValidBody()` holds the default `Body`. `ValidBody::move_to(position, velocity, acceleration)` sets the three and keeps the other fields; inline, it tests the six components on their bits, as `validate()` does: a value is finite when its magnitude bits lie below those of infinity. Otherwise it throws `std::invalid_argument` and leaves the body unchanged.
2. **`StallMover::body` a `ValidBody`.** `validate(settings, movers)`, which `StallDetector::observe()` and `RightOfWay::step()` call, no longer validates the bodies. The detector reads a body's position through `body()`.
3. **Lab moves last tick's bodies.** `i4sim::detail::assign_valid(to, from)` moves `to` with `move_to()` when every other field of `from` has `to`'s bits and neither has vertices, and otherwise assigns `ValidBody(from)`. The stall observation and RIGHT OF WAY's movers take every body this way, into last tick's entries.

## Affected areas

Kinetra: `include/kinetra/simulation/physics.h`, `src/simulation/physics.cpp`, `include/kinetra/simulation/stall_detector.h`, `src/simulation/stall_detector.cpp`, `tests/stall_detector_tests.cpp`, `tests/right_of_way_tests.cpp`, `tests/weighted_navigation_tests.cpp`, `tests/consumer/main.cpp`, `docs/engine/navigation.md`, `docs/engine/math-physics.md`, `docs/roadmap.md`, this document and the design index. The public API changes: `StallMover::body` is a `ValidBody`, which a caller assigns instead of setting fields of a `Body`.

Lab: `labs/i4sim/include/i4sim/simulation/detail/geometry.h`, `labs/i4sim/src/simulation/stall_detector.cpp`, `labs/i4sim/src/simulation/motion_step.cpp`, `labs/i4sim/tests/simulation_tests.cpp`, `labs/i4sim/tests/README.md`, `docs/performance.md`, `docs/roadmap.md`, and the `external/Kinetra` pointer.

## Test plan

| Behavior | Test | Level |
| --- | --- | --- |
| A default `ValidBody` is the default body; `move_to()` sets the motion, keeps the other fields, and rejects a nonfinite component in each of the three, leaving the body as it was | New in `kinetra_tests`: *a default valid body is the default body, and move_to changes only its motion* | Targeted |
| The detector and the right of way behave as before on valid bodies | The existing cases of `stall_detector_tests.cpp` and `right_of_way_tests.cpp`, their movers built as `ValidBody` and moved with `move_to()`; the case of an invalid body is gone, as no `StallMover` can hold one | Targeted |
| An external consumer builds against the new `StallMover` | `tests/consumer` | Full |
| `assign_valid()` makes a valid body `from`, bit for bit, whether it moves it or validates it in full, and rejects an invalid body, leaving it unchanged | New in Lab's `kinetra_i4sim_tests`: *a valid body takes every field of the body it is given, and rejects an invalid one*. With values compared instead of bits it fails 2 of its 85 checks, without the mass 8 | Targeted |
| Whole runs unchanged | i4sim's golden, pressure, contact, simulation, controller and benchmark tests (`^kinetra_i4sim`), and Lab's other suites | Full |
| Summaries unchanged | `kinetra_i4sim --ticks N --seed S --output DIR` on `test-environment`, `1680x960+` and `3840x2400` (300,000 ticks), `4320x2400` (200,000) and `8640x4800` (30,000), seeds 42 and 7: `summary.json` byte-identical to Lab `main`'s | Targeted |
| Motion unchanged | `kinetra_i4sim_motion_benchmark --ticks 50000` in twelve modes, two with RIGHT OF WAY: every column but `elapsed_ms` and `ticks_per_second` equal to Lab `main`'s | Targeted |
| Fewer instructions | callgrind on `3840x2400` (40,000 ticks), `8640x4800` (5,000) and `test-environment` (100,000), seed 42 | Targeted |
| Faster runs | `kinetra_i4sim --ticks 1000000 --seed 42` on `test-environment` and `3840x2400`, `--ticks 200000` on `8640x4800`, hotspot 15 and this step interleaved on one pinned core, seven runs each, the median | Targeted |

## Verification

On 2026-11-28, `headless` preset (Release, GCC 13.3), cloud machine with four cores, against Lab `a196b46` (hotspot 15) with Kinetra `222eacd`:

- Kinetra: the library and its tests built with `KINETRA_WARNINGS` in Release, no warnings; `ctest` 331 of 331, and 335 of 335 after merging Kinetra `main` with Kinetra#87 (`bdce123`), on which Lab's checks below were run again: the summaries, every headless test and the `dev` build with the runtime. The external consumer (`tests/consumer`, without graphics) builds and returns 0.
- Lab: the ten summaries (five floors, seeds 42 and 7) byte-identical to Lab `main`'s after every step; the motion benchmark in twelve modes equal to Lab `main`'s but the times, two of them with RIGHT OF WAY, whose movers take their bodies through `assign_valid()` too.
- Lab: `ctest --preset dev -R '^kinetra_i4sim'` 208 of 208, the i4sim targets built in `dev`, where warnings in `labs/i4sim` are errors: no warnings; every headless target built and `ctest -LE soak` 359 of 359.
- Instructions (millions), seed 42:

  | Run | Hotspot 15 | Valid bodies, `move_to()` out of line | Inline, by arithmetic | Inline, on the bits | In all |
  | --- | --- | --- | --- | --- | --- |
  | `3840x2400`, 40,000 ticks | 1,751 | 1,747 | 1,706 | 1,711 | −2.3% |
  | `8640x4800`, 5,000 ticks | 1,061 | 1,059 | 1,037 | 1,040 | −2.0% |
  | `test-environment`, 100,000 ticks | 1,712 | 1,707 | 1,662 | 1,667 | −2.6% |

  Between the second and the third column `assign_valid()` also came to compare the eight floats as one block instead of one by one. On `3840x2400` the engine's `StallDetector::observe()` fell from 151.6 to 73.6 million instructions, and Lab's stall observation around it rose by 38 million, the comparison and the moves.
- Ticks per second, hotspot 15 and this step interleaved on one pinned core (`taskset -c 2`), seven runs each, on a machine whose rate varied by up to 36% between runs: `kinetra_i4sim --ticks 1000000 --seed 42` on `test-environment` from 508,600 to 525,500, on `3840x2400` from 190,700 to 208,500; `--ticks 200000` on `8640x4800` from 15,980 to 16,530. The medians of the paired ratios are 1.05, 1.10 and 1.04, more than the instruction counts give and within the variation; the instruction counts are the measure of this step.
- The new Lab case fails as the test plan says when its comparison is by value or leaves out the mass.
- `clang-format`, `check_docs.py` in both repositories, `check_copies.py`.

## Review

The author's review of both diffs, 2026-11-28, with `/code-review` at medium effort, which found the body the detector sees equal to the mover's bit for bit and six further points, all fixed:

- **`move_to()` under fast-math** (important, in both repositories). The arithmetic test, inline in a public header, compiled with the consumer's flags, and under `-ffast-math` GCC dropped the rejection: fixed, the test works on the bits. Lab's fast path follows it.
- **`offsetof` on `Body`.** It needs a standard-layout type, which `Body` is with GCC's and Clang's `std::vector`: Lab's `assign_valid()` asserts `std::is_standard_layout_v<kinetra::Body>` beside its offsets.
- **The contract.** It said only `move_to()` changes a `ValidBody`; an assignment of another one does too. Both keep it valid; the header and the math page say so.
- **The message.** `move_to()` threw `validate()`'s message about mass and dimensions; it has its own now.
- **The documents.** They were not yet committed when the review ran; they are, with the roadmap and the design index, and Lab's pointer follows the commit.
- **Exactness.** When every other field has the same bits, `move_to()` copies the motion as it is, `-0` included, so the body held is `from` bit for bit; any other body is assigned as `ValidBody(from)`, validated in full. The new Lab case fails when the comparison is by value or leaves out a field, and the summaries and the benchmark's twelve modes, two with RIGHT OF WAY, are unchanged.

## Pull request

**perf(simulation): hotspot 16, valid bodies for the stall detector**, `perf/stall-valid-bodies` → `main`.

### Summary

The next step of *Speed up shared simulation paths in long headless runs*: `StallMover::body` is a `ValidBody`, so `StallDetector::observe()` and `RightOfWay::step()` no longer validate every mover's body every step, and `ValidBody` gains a default constructor and `move_to()`, which moves a body checking only its motion. With Kinetra-Lab's use, i4sim runs 2.0–2.6% fewer instructions, every result unchanged.

### Changes

- `ValidBody()`: the default `Body`. `ValidBody::move_to(position, velocity, acceleration)`: inline, the six components tested for finiteness on their bits; `std::invalid_argument` otherwise, the body unchanged.
- `StallMover::body` a `ValidBody`; `validate(settings, movers)` checks targets, destinations and states only.
- Tests: a new case for the default and `move_to()`; the stall detector's and the right of way's movers built as `ValidBody`; the external consumer updated.
- `docs/engine/navigation.md`, `docs/engine/math-physics.md`, `docs/roadmap.md`, this document and the design index.

### Verification

See [Verification](#verification): Kinetra's 335 tests and the external consumer; in Lab the ten summaries byte-identical, the motion benchmark in twelve modes equal but the times, i4sim's 208 tests in `dev` without warnings and Lab's 359 headless tests; instructions and pinned-core rates against hotspot 15.

### Review notes

See [Review](#review).

### Dependencies and merge order

Kinetra-Lab#175 (`ccr-2631fa8a-j80gp9`) records this branch's head and uses the new `StallMover`; this pull request merges first, with a merge commit, then Lab's, then the pointer-only pull request that `lab-pointer` opens. Kinetra#87 (steering force diagnostics) merged before it by agreement, and this branch took Kinetra `main` after it.

### Follow-up

The roadmap item stays in *Next* ([open points](#open-points)).

## Open points

- After this step, on `3840x2400`: `kinetra::validate(Body)` 3.0% self, nearly all of it steering's once-a-tick validation; `steer` 11.3% with what it calls; `SpatialGrid::query` 9.0%, mostly from Lab's `surroundings`, and `SpatialGrid::rebuild` 4.4%; the stall detector 4.3%, of which 1.4% the target, destination and state checks. In Lab: `surroundings` 18.8% with the query, contact resolution 15.5%, production 10.1% with routing (`WeightedGrid::path` 3.7%), the stall observation 10.1% with the engine's detector.
- Lab's stall observation compares every mover's other fields with the valid body it holds, about 35 instructions a mover, to know that only the motion changed. A caller that knows it, as Lab could if its movers' bodies were `ValidBody` values themselves, would skip the comparison; that is a larger change in Lab.
