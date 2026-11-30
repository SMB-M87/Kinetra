# Refactor program, base step 1: the math sweep

Status: implemented · Branch: `ccr-97da8b8a-xhyxez`, with Kinetra-Lab `ccr-97da8b8a-xhyxez` · Related: [Lab's refactor program](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-refactor-program.md#lanes), [roadmap](../roadmap.md#now), [ADR 0019](../decisions/0019-mechanisms-without-game-rules.md)

The first step of the refactor program's base step, which the user put first in both roadmaps on 2026-11-30 and asked to pick up on 2026-11-30: the small pure functions that the labs each wrote by hand move to Kinetra, and every lab calls them, with the bits it computed before. It comes before the lab lanes so that parallel lanes do not each add the same function ([program, decisions](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-refactor-program.md#the-program)).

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

The program's survey listed the mathematics in Lab that no roadmap item covered ([program, problem](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-refactor-program.md#mathematics-in-lab-not-yet-on-a-roadmap)). A search of `labs/`, `tools/` and `launcher/` at Lab `93b1c79` and Kinetra `6f40856`, with the patterns of each function, found these copies outside tests:

| Function | Copies |
| --- | --- |
| An angle wrapped to [-pi, pi] by `std::remainder(a, 2 pi)` | Dotio `ai/wander.cpp:23` (`wrapped`, called twice), Demo `world/scene.cpp:74` and `world/agent.cpp:90` and `:99`; in Kinetra `physics.cpp:484` and `:782`, `priority_steering.cpp:353` and `lerp_angle` in `math.h` |
| The unit vector of a heading | Dotio `ai/wander.cpp:18` (`direction`, `{cos h, sin h}`), Demo `world/agent.cpp:102` (`rotated({1, 0}, h)`); in Kinetra `priority_steering.cpp:350` |
| The length of a polyline | i4sim `simulation/geometry.cpp:8` (`route_remaining`, from a start, nine callers) |
| The length of a closed loop | Demo `world/showcase.cpp:20` (`loop_length`) and `world/scenarios.cpp:301` |
| A box's center and half extents | i4sim `simulation/geometry.cpp:17`, `simulation/traffic.cpp:35` (`box_over`) and `presentation/world_view.cpp:288` |
| A box moved out or in by a margin | i4sim `simulation/traffic.cpp:30` (in, `in_pocket`) and `:387`, `simulation/motion_step.cpp:641`, Demo `world/scene.cpp:289` |
| A mirror of Y | i4sim `simulation/view.h:18` (`flip_y`, 53 uses, also in `tools/capture`), Dotio `application.h:28-32` (`to_world`, `from_world`) and `application.cpp:127` |
| A vector's finiteness | Demo `world/showcase.cpp:11` (`finite_vector`, which is `kinetra::finite`) |
| The largest centered circle inside a body | Demo `presentation/renderer.cpp:45` (`inner_radius`), a copy of Kinetra's private one in `physics.cpp:26` with another polygon formula |

## Goals and non-goals

Goals:

- Each function above exists once, in Kinetra's public `math.h` or `physics.h`, with a `///` contract and engine tests that fail when its rule is left out, under translation and at another scale where it is geometry.
- Every copy in Lab's `labs/*/src`, `labs/*/include` and `tools/capture/src` calls the Kinetra function, and Kinetra's own copies do too.
- No recorded result changes: every golden, fingerprint, pressure line and characterization in both repositories passes unchanged.

Non-goals:

- The rest of the base step: `Pipeline`, `Every`, `StateMachine`, `EventLog`, `ContactTracker`, `LayerSet` and the CI check with its allowlist, each a later step ([roadmap](../roadmap.md#next)).
- Dotio's own spatial hash, a replacement with a new recording; i4sim's `box_over` and the other mechanisms of the i4sim lane; the capture tool's `intercept_time`, in the capture lane.
- Tests that compute an expected value by hand: an independent computation is the point of such a check, and the coming CI check reads only sources.

## Decisions

The program settled the scope; these are the agent's choices within it, none load-bearing, since each keeps every result and can be renamed in one search.

| Decision | Choice | Why |
| --- | --- | --- |
| Where the functions live | The pure functions in `math.h`, the box helpers as members of `Aabb`, `inner_radius` in `physics.h` beside `bounding_radius` | The program allowed `math.h` or a geometry header; `math.h` already holds `polyline_within`, `lerp_angle` and `Aabb`, and a header for six small functions would split one topic |
| Names | `wrapped_angle`, `unit_vector`, `flip_y`, `polyline_length` (with and without a start), `loop_length`, `Aabb::center`, `Aabb::half_extents`, `Aabb::expanded`, `inner_radius` | The participles follow `normalized`, `limited` and `rotated`; `flip_y`, `half_extents` and `inner_radius` keep the names the labs and `Body` use |
| One function to move a box out or in | `expanded(margin)`, where a negative margin shrinks | `min - (-d)` is `min + d` bit for bit in IEEE arithmetic, so i4sim's pocket keeps its bits, and one function has one contract. Chosen over a `shrunk` beside it |
| The unit vector's arithmetic | `{cos(a), sin(a)}`, Dotio's and Kinetra's steering's | Demo's `rotated({1, 0}, h)` gives the same bits except the sign of a zero Y at `h` = -0, where the rotation adds `+0`. Demo's goal is a sum with the body's position, so the sign of that zero survives only at a position of exactly zero on that axis, and then only as the sign of a zero. The goldens decide (*Verification*) |
| `inner_radius`'s arithmetic | Kinetra's, `cross(a, b) / length(b - a)` per edge, now public | `World::step` bounds its resting tolerance with it, so another formula would change every recording. Demo's copy measured the distance to each edge as a segment, which for the convex outline `validate()` accepts is the same number in exact arithmetic; it only places the start of a route drawn over a body, so a last-bit difference moves no recorded result. Demo's guard for a polygon without vertices goes: `validate()` rejects such a polygon, and the renderer draws the world's validated bodies |
| A closed loop's length | `loop_length(points)`, added beside `polyline_length` | Demo computed it twice with the same loop; the closing leg is added last, as both did, so the start of Demo's second fleet keeps its bits |
| i4sim's `route_remaining` | Removed; its nine callers call `polyline_length(position, route)` | It was the copy itself, a one-line forward afterwards |
| Branch name | The session's branch, `ccr-97da8b8a-xhyxez`, in both repositories, in place of `refactor/<topic>` | The cloud session may push only that branch |

## Design

Every function is inline or `constexpr` in the header, except `inner_radius`, which moves out of the anonymous namespace of `physics.cpp`.

- `wrapped_angle(a)` is `std::remainder(a, 2 * std::numbers::pi_v<float>)`. The literals the copies used, `6.283185307f` and `6.28318530718f`, and `2 * 3.14159265358979f` in `lerp_angle`, are the same float; a `static_assert` in the tests says so.
- `unit_vector(a)` takes this header's `cos` and `sin`, so it rounds alike on every C library.
- `polyline_length(points)` adds the distances between neighbors in order; `polyline_length(start, points)` begins with the leg from `start`, as `polyline_within` reads a route; `loop_length(points)` adds the closing leg last. `distance(a, b)` is `length(a - b)`, and `length(-v)` is `length(v)` bit for bit, so the direction in which a copy subtracted does not matter.
- `Aabb::center()` is `(min + max) / 2`, `half_extents()` is `(max - min) / 2` and `expanded(margin)` is `{min - margin, max + margin}`, the expressions the copies wrote.
- `flip_y(p)` is `{p.x, -p.y}`. Dotio's `to_world` becomes `flip_y(p) / 25`: negation is exact, so `-(y) / 25` and `-(y / 25)` are the same float.
- Lab's calls reach the functions by qualification or by argument-dependent lookup on `kinetra::Vec2`, so i4sim's unqualified `flip_y` calls compile unchanged once `i4sim::flip_y` is gone.

## Affected areas

Kinetra: `include/kinetra/simulation/math.h`, `include/kinetra/simulation/physics.h`, `src/simulation/physics.cpp`, `src/simulation/priority_steering.cpp`, `tests/simulation_tests.cpp`; the [math and physics contracts](../engine/math-physics.md), the [simulation guide](../../src/simulation/README.md), the [test map](../../tests/README.md#test-map) and both roadmaps. Public API: new functions only; nothing is removed or renamed.

Kinetra-Lab: Dotio `ai/wander.cpp`, `application.h`, `application.cpp`; Demo `world/agent.cpp`, `world/scene.cpp`, `world/scenarios.cpp`, `world/showcase.cpp`, `presentation/renderer.cpp`; i4sim `simulation/view.h` (its `flip_y` removed), `simulation/detail/geometry.h` and `geometry.cpp` (`route_remaining` removed), `goals.cpp`, `make_way.cpp`, `motion_step.cpp`, `predictive_passing.cpp`, `routing.cpp`, `traffic.cpp`, `presentation/world_view.cpp`, `controller.h`, the i4sim README and two test files that named `i4sim::flip_y`; `tools/capture/src/tour/tour_script.cpp`; the Kinetra pointer.

## Test plan

| Goal | Check |
| --- | --- |
| Each function keeps its contract | New cases in `kinetra_behavior`: the wrapped angle in range and exact, with the two literals equal to the float of 2 pi; the unit vector bit for bit against `cos` and `sin`; `flip_y` and its inverse; a box's center, half extents and margin under translation and at 1024 times the scale, with the negative margin's bits; a polyline's and a loop's length under translation and scale, and against a hand-written loop where the order of the legs changes the float; `inner_radius` of a circle, a box on either axis, a polygon whose nearest edge is first and then last, moved and turned, and a regular hexagon |
| Each case fails without its rule | A mutation per rule: `fmod` for `remainder`, sine and cosine swapped, X mirrored, the center as a difference, the margin inverted, the first leg skipped, the start never moved on, the closing leg dropped or added first, a polygon's last edge only, a box's X only |
| Kinetra's own copies keep their bits | Every Kinetra suite, physics and steering included, unchanged |
| No recorded result changes in Lab | Every Lab suite in `headless` (logic, goldens, fingerprints, pressure lines, soaks) and the presentation and capture suites in `graphics`, unchanged; Full level through both pull requests' CI |
| No copy stays behind | `git grep --recurse-submodules` for each removed name (`route_remaining`, `finite_vector`, `i4sim::flip_y`, `wrapped(`, `direction(`) and each pattern of the problem table |

## Review

The author's review of the complete diff in both repositories:

- **A mutation that did not compile ran the old test binary.** The first mutation of `loop_length` called the overload with a start, declared below it, so the build failed and `ctest` ran the binary from before; it "passed". Rerun with a mutant that compiles and a check of the build's status: the case fails. `loop_length` now stands below both overloads.
- **A loop on which the order of the legs did not matter.** The first loop case gave the same float with the closing leg added first or last, so it could not show the order the contract names. It now uses a loop, found by a search over float sums, on which the two orders differ (23.2218647 against 23.2218628).
- **`math.h` used `std::size_t` without `<cstddef>`.** Included.
- **Kinetra's remaining `rotated({1, 0}, angle)`** in `physics.cpp:50` and `runtime.cpp:475` stay: physics would change in the sign of a zero at an angle of -0, and neither is a copy the program listed.
- **2 pi literals that spread points around a circle** (Demo's scenarios and terrain, Kinetra's debug circle and `regular_polygon`) are no wrapped angle and stay.
- **Tests that compute an expected value by hand** stay as they are (*Goals and non-goals*).

## Verification

Kinetra at `3e1ca9f` and the include fix after it, Lab at its branch with the pointer on Kinetra's branch.

| Scenario | Command | Result |
| --- | --- | --- |
| Lab before the change | `cmake --preset headless`, `cmake --build --preset headless`, `ctest --preset headless -j4` on Lab `main` `93b1c79` | 435 of 435 passed |
| Kinetra's suites, the new cases included, warning-free | `cmake --build --preset dev`, `ctest --preset dev -j4` in Kinetra | 470 of 470 passed, no warning |
| Each new case fails without its rule | One mutation at a time, rebuilt and run with `ctest --preset dev -R '<case>'`: `fmod` for `remainder`; sine and cosine swapped; X mirrored (a `static_assert` fails); center as a difference (a `static_assert` fails); margin inverted; first leg skipped; start never moved on; closing leg dropped; closing leg added first; a polygon's last edge only; a box's X only | Each fails on its case; restored, all pass |
| No recorded result changes in Lab (goldens, fingerprints, pressure lines, characterizations, soaks) | `cmake --build --preset headless`, `ctest --preset headless -j4` | 435 of 435 passed, as before |
| Lab's Full-level targets, warning-free | The `dev` targets and regex of `python3 tools/verify/verify_impact.py`: `cmake --build --preset dev --target …`, `ctest --preset dev -R '…'` | Built with no warning; 467 of 467 passed |
| Presentation, capture and smoke runs | `cmake --build --preset graphics --target kinetra_demo_presentation_tests kinetra_demo kinetra_i4sim_presentation_tests kinetra_i4sim kinetra_capture`, `xvfb-run -a ctest --preset graphics -L graphics -R '<regex of the tool>'` | Built with no warning; 27 of 27 passed |
| No copy stays behind | `git grep --recurse-submodules -n -F` for `route_remaining`, `finite_vector`, `i4sim::flip_y`, `std::remainder`, `6.283185`, `rotated({1, 0}`, `cos(heading)`, and a regular expression for a box's center and half extents; `check_copies.py --base origin/main` with each name | Only the Kinetra functions themselves and the cases under *Review* remain; every page hit names the new home |
| Docs | `python3 tools/check_docs.py` in both repositories | All links resolve |
| Full | Both pull requests' CI | See the pull requests |

## Pull request

**feat(simulation): the math sweep, the labs' pure functions in Kinetra with the same bits**

Summary: step 1 of the refactor program's base step. `wrapped_angle`, `unit_vector`, `flip_y`, `polyline_length`, `loop_length`, `Aabb::center`, `half_extents` and `expanded` in `math.h`, and `inner_radius` public in `physics.h`, each with the arithmetic the labs used; Kinetra's own copies and every lab call them (Kinetra-Lab's pull request), and every recorded result is unchanged. Merges before Kinetra-Lab's, with a merge commit.

## Open points

- The rest of the base step stays on the [roadmap](../roadmap.md#next): `Pipeline`, `Every`, `StateMachine`, `EventLog`, `ContactTracker`, `LayerSet`, and Lab's CI check with its allowlist, which keeps new copies of these functions out of Lab.
