# Core tests

The executables here verify Kinetra's reusable behavior: every engine suite, and a separate consumer project that proves the public headers and targets work from outside the repository. Application tests belong to Kinetra-Lab.

## Table of contents

- [Test map](#test-map)
- [Execution](#execution)
- [External consumer](#external-consumer)
- [Adding a suite](#adding-a-suite)

[Project overview](../README.md) · [Documentation index](../docs/README.md)

## Test map

Every suite is a doctest executable named `kinetra_<file>`, after its source (`kinetra_box_move_tests` from `box_move_tests.cpp`); the two exceptions are `kinetra_tests` (`simulation_tests.cpp`) and `kinetra_engine_runtime_tests` (`runtime_tests.cpp`). CTest names each case `<prefix>:<case>`, so `ctest -R '^<prefix>'` selects a suite. The case names in each source are the detailed list of what it checks.

Two habits run through the suites, so a row does not repeat them. A mechanism moved in from a lab runs its scenes at two world scales or more, the second at a translated origin, and is checked bit for bit against the plain computation or the hand-written code it replaced. Invalid input is checked to throw and change nothing.

| Source | CTest prefix | Covers |
| --- | --- | --- |
| **Geometry and physics** | | |
| [simulation_tests.cpp](simulation_tests.cpp) | `kinetra_behavior` | Geometry and `math.h` (the C-library-independent `sin`, `cos`, `exp`, `atan2`, `asin`; `advance`; intercept time; `orient2d` and the exact sum behind it against 128-bit integer arithmetic), physics, `steer` (its bounded escape's cuts of the escape and of seek, the way around a blocked goal, the stop before a goal within the clearance, a waypoint on the way within the bounds of one or two obstacles, the same result for every order of the obstacles, walls read only by it and the mover that gives way), spatial and collision grids, the clocks, `random.h`, camera, and a 400-body stability run |
| [polygon_tests.cpp](polygon_tests.cpp) | `kinetra_polygons` | Convex validation, with exact predicates within an ulp of collinear, exact contacts, transformed geometry, inertia, navigation around polygons, settling |
| [geometry_tests.cpp](geometry_tests.cpp) | `kinetra_geometry` | Support functions, hulls and Minkowski sums; GJK's distance against brute force; EPA's depth and normal against SAT's on 10^5 random pairs; time of impact, also for a pair within the touching distance only near the end; a thin box turning fast against a wall without tunnelling at any step with `RotationalSweep::on`; `on` equal to `off` without a turning box; exact signs against `orient2d` |
| [sweep_tests.cpp](sweep_tests.cpp) | `kinetra_sweeps` | Circle sweeps: timing, corners, containment, thin walls, remaining travel, bounded bounces |
| [translation_sweep_tests.cpp](translation_sweep_tests.cpp) | `kinetra_translation_sweeps` | Every convex translation pair: timing, orientation, misses, thin walls, repeated impacts |
| [moving_contact_tests.cpp](moving_contact_tests.cpp) | `kinetra_moving_contacts` | Moving/moving contacts: pair sweeps, crossing and overtaking, chains in time order, resting gaps, the event-budget fallback |
| [contact_response_tests.cpp](contact_response_tests.cpp) | `kinetra_contact_response` | Elastic contacts conserving momentum and energy at 60 and 120 Hz, off-center impacts, thin-wall tunneling, a body resting on a wall |
| [world_handles_tests.cpp](world_handles_tests.cpp) | `kinetra_world_handles` | `World`'s handles: swap-remove, stale and forged handles, slot reuse, `clear()`, copies, the broad phase after removals, repeatable steps |
| [world_sleep_tests.cpp](world_sleep_tests.cpp) | `kinetra_world_sleep` | Sleeping bodies: every field kept bit for bit, a seeded run against sleep kept by hand, a body resting on a sleeper, sleep through removal, copies and a throwing step |
| **Outside `World`** | | |
| [broad_phase_tests.cpp](broad_phase_tests.cpp) | `kinetra_broad_phase` | `BoundsCache`, `OverlapSweep` (NaN, infinite and inverted boxes included) and `WideQuery` against the plain computation over seeded runs |
| [box_move_tests.cpp](box_move_tests.cpp) | `kinetra_box_moves` | `clear_box_move` (gap, flush, corners, ties, a seeded run of 4,000 scenes, the flush derived from two centers at millimetre coordinates), `box_pair_time_of_impact` (head-on, glancing and sliding pairs, a pair inside the gap, a seeded run of 4,000 scenes for no entry, the fixed point, order and the fixed obstacle, a closing pair stepped at 200 and 1600 steps per second, the derived flush, invalid input), `FlushExit::at_touch` for both (i4sim's contact as a regression, leaving a flush axis at touching, ties and a corner flush on both, and seeded runs of 4,000 scenes, half flush on one axis, that never end overlapping on both axes deeper than flush where the default does), `box_body`, `circle_body`, `swept_path_overlaps` |
| [box_route_tests.cpp](box_route_tests.cpp) | `kinetra_box_route` | `fitting_point`, `shortest_clear_path` against Floyd-Warshall, `route_around_boxes` around boxes, against the node limit and over seeded routes |
| [chunk_cache_tests.cpp](chunk_cache_tests.cpp) | `kinetra_chunk_cache` | `ChunkCache` in three frames of other chunk sizes and origins: order, edges, margin, kept and generated chunks, limits, a throwing generator, copies |
| **Planning and steering** | | |
| [navigation_tests.cpp](navigation_tests.cpp) | `kinetra_navigation` | Settings validation, swept clearance, exact and projected goals, the same routes at three scales, exact segment crossings, Theta* against A* |
| [weighted_navigation_tests.cpp](weighted_navigation_tests.cpp) | `kinetra_weighted_navigation` | Weighted planning, Theta* against A* on random grids, rectangular clearance, merged borders; priority steering against a reference that tests every pair of steps, its limits, encounter and wanted velocity |
| [route_follower_tests.cpp](route_follower_tests.cpp) | `kinetra_route_follower` | Starting, replanning, target policies, arrival, `stop`, a throwing planner; two followers written as Demo writes them, tick for tick on a real `Navigation`; `translate` mid-trip against a trip in the moved frame, bit for bit |
| [path_smoothing_tests.cpp](path_smoothing_tests.cpp) | `kinetra_path_smoothing` | The shortcut's run in sight, corridor cells and portals, the funnel against a brute-force shortest path through its portals, every method on random `WeightedGrid` and `Navigation` routes without a blocked segment, the spline's fallback span by span, scaling by powers of two bit for bit, `smoothed()` as a follower's planner |
| [distance_field_tests.cpp](distance_field_tests.cpp) | `kinetra_distance_field` | Fast marching: travel times equal to Dijkstra's along the axes through the goal, on square and rectangular cells; a point source within the first-order error of the straight-line distance; on seeded random grids the same reachable cells as Dijkstra's, times between the eight-neighbor route over its octile error and the route of side moves, a few percent from Dijkstra's on the whole with equal weights; descent along `direction()` from every reachable cell reaching the goal without entering a blocked cell; a footprint wider than a gap; determinism bit for bit; invalid input |
| [slot_tracking_tests.cpp](slot_tracking_tests.cpp) | `kinetra_slot_tracking` | `track_slot`: the law, the cap at the top speed, convergence onto a slot moving along a circle and onto one that stops, the offset closing at the gain's rate, determinism, invalid input |
| [avoidance_tests.cpp](avoidance_tests.cpp) | `kinetra_avoidance` | Limits, infeasibility, time units, rectangles, crowds of 2 to 16 agents, `first_contact`, the tangent side with exact predicates |
| [avoidance_shape_tests.cpp](avoidance_shape_tests.cpp) | `kinetra_avoidance_shapes` | Turned rectangles and mixed circle/rectangle pairs, corners, corridors, rings, `first_contact` against analytic times; moved, turned and rescaled |
| [avoidance_guarantee_tests.cpp](avoidance_guarantee_tests.cpp) | `kinetra_avoidance_guarantee` | `AvoidanceGuarantee::hard`: off by default; braking always admitted, at full speed head-on and against a turned wall; the relaxation never past a hard constraint; a noncooperative body that keeps its velocity; `guarantee_bounds` and `SweptNeighbors` against a pair that only swept bounds bring together; a pair that starts too close; the binding neighbor; a column of followers at Demo's slot distance that keeps its speed and Demo's follower of tick 202 that is not held back; a hard-only wall without an ORCA plane; agents moved by `World::step`, whose free motion is `world_step_position` bit for bit; power-of-two scaling bit for bit; invalid settings and polygons. [guarantee_crowd.h](guarantee_crowd.h) holds the gap measured by geometry of its own and the random crowds |
| [avoidance_guarantee_property_tests.cpp](avoidance_guarantee_property_tests.cpp) | `kinetra_avoidance_guarantee_property` | Label `slow`, about 2 s per case in Release and 20 s in Debug: no pair below the clearance in 10^6 randomized updates of cooperating crowds of circles, boxes, turned boxes and polygons among fixed walls, with `SweptNeighbors` choosing the neighbors, at steps of 1/20 to 1/1000 and scales of 1/4 to 1024, while the crowds keep moving; once with each `StepDisplacement`, the second moved by `world_step_position` |
| [reciprocal_steering_tests.cpp](reciprocal_steering_tests.cpp) | `kinetra_reciprocal_steering` | `reciprocal_steer` bit for bit against `steer` and `avoid_collisions` in turn, both preferred velocities, swaps past a wall and a ring of eight |
| **Coordination** | | |
| [passing_coordinator_tests.cpp](passing_coordinator_tests.cpp) | `kinetra_passing_coordinator` | Passing plans through a minimal host: formation, side choice, obstruction, waits, priority, timeouts, cancellation, footprints of every shape; `translate` in every phase of a plan against a coordinator in the moved frame, bit for bit, on an exact grid |
| [stall_detector_tests.cpp](stall_detector_tests.cpp) | `kinetra_stall_detector` | Stall episodes: threshold, every reason and its order, restarts, absent movers, the movers asked for only at an onset |
| [progress_windows_tests.cpp](progress_windows_tests.cpp) | `kinetra_progress_windows` | Waiting by displacement: an oscillation waits and 11 mm/s never does at 200 to 3,200 steps per second, a step that does not divide the window, boundaries on their tick, a goal change, a tick without expected progress, partial windows, agents that leave and return, invalid input |
| [right_of_way_tests.cpp](right_of_way_tests.cpp) | `kinetra_right_of_way` | Grant and window, pushers and head-on pairs, early ends, the shared tests with the stall detector, the clearing direction |
| [make_way_tests.cpp](make_way_tests.cpp) | `kinetra_make_way` | The beneficiary's route first, the nearest checked refuge and return, search limits, timeouts, cancellation, obstruction |
| [traffic_tests.cpp](traffic_tests.cpp) | `kinetra_traffic` | FIFO order, eligibility, grants never revoked, occupied zones, invalid snapshots |
| [graph_tests.cpp](graph_tests.cpp) | `kinetra_graph` | Strongly connected components against brute-force reachability on seeded random graphs, the reverse topological numbering, the same result for every order and repeat of the edges, a path and a cycle of 10^5 edges without recursion; `WaitForGraph`'s cycles against brute force, their order, holders, reset and invalid waits |
| [assignment_tests.cpp](assignment_tests.cpp) | `kinetra_assignment` | `min_cost_assignment` against brute force over every assignment of seeded random matrices of every size up to 8 by 8, real and tied integer costs, with excluded pairs; the most pairs before the least cost; leftover rows and columns; the fixed result of tied optima; no improving exchange on 100 by 100 and 100 by 120; invalid costs |
| [reservations_tests.cpp](reservations_tests.cpp) | `kinetra_reservations` | The roadmap of a footprint on a grid, any-angle within a sight range and SIPP's straight route on it; an edge's blocked departures against fine departures checked by time of impact, also for a conflict shorter than the time tolerance and at a reservation's first and last instant; prioritized fleets on random roadmaps, half of them any-angle, with no two planned trajectories within the clearance, by time of impact and by sampling every 5 ms; SIPP's arrival within one step of a space-time search at a 20 ms step; waiting for a standing reservation, a goal that cannot be held, an unsafe start; the same plans at twice the scale, bit for bit; invalid input |
| **Integration** | | |
| [convergence_tests.cpp](convergence_tests.cpp) | `kinetra_convergence` | The integration scheme: `integrate_velocity` and `relaxation_time` against their contracts; an exact relaxation that follows the continuous model at every step; `steer`, `avoid_collisions` and `reciprocal_steer` with the exact relaxation, `priority_steer` and `World::step`, each at a sixteenth to a 128th of the time constant with an observed order between 0.8 and 1.2; the exact relaxation's error at a step as long as the time constant under one step's travel and under the linear one's; an overlap escape alone exact at every step; `steer`'s bounded escape on i4sim-sized encounters: no turn back at 200 to 1600 steps per second where the escape turns back every update, no steering into a corner between two neighbors, out of the clearance between a standing and a parked neighbor against a wall, two movers within each other's clearance passing without a dance, seek and no step toward a neighbor that drives away within the clearance, both faults from i4sim's dumps, standing where neighbors close every way out, with walls given to it past a parked neighbor, backing off where a wall and a neighbor close every side, two movers head-on in a corridor too narrow for both where one gives way whichever steers first, flush along a wall as without it, stepping out of the way of a neighbor that holds the goal and heads through the agent given that neighbor's goal, also from i4sim's dumped state where a wall and a parked mover close both sides beside it, and standing where that frees no way, two movers whose goals lie within each other, of whom the smaller steps aside whichever moves first (i4sim's movers 25 and 93), or the other where the one that gives way is cornered (i4sim's movers 8 and 9), a velocity that an update would leave subnormal ended at zero, no back off from a parked neighbor beyond the waypoint (i4sim's movers 77 and 5), going around a parked neighbor to pass a waypoint within its widened bounds, the same path for every order of the neighbors, also where two hold the waypoint, i4sim's mover 0 alike for either order of its two neighbors, and the same path and the same time to pass at 200 and 1600 steps per second |
| **Power-of-two scaling** | | |
| [scaling_bodies_tests.cpp](scaling_bodies_tests.cpp) | `kinetra_scaling_bodies` | Geometry, contacts, sweeps, an impulse, `World::step`, broad phases, raster queries and box moves at 2^-2, 2^3 and 2^10, bit for bit; every tolerance and threshold of `ContactSettings` scaled ([relation](../src/simulation/README.md#power-of-two-scaling)). Built again as `kinetra_scaling_bodies_relative` with the rounding guards relative and unscaled ([guards](../src/simulation/README.md#rounding-guards)) |
| [scaling_motion_tests.cpp](scaling_motion_tests.cpp) | `kinetra_scaling_motion` | A planned and steered walk, steering forces, priority-steered boxes on a weighted grid, one avoidance decision, passing and its coordinator, stall episodes and waiting windows, bit for bit; a reciprocal crowd, also with exact predicates, and an infeasible decision with the avoidance tolerances scaled; a route planned with exact predicates; steering's minimum avoidance speed, the overlap push and `route_target`'s lookahead scaled; tangent steering with its gain and lengths scaled; steering and an overlap escape with the exact relaxation; steering's bounded escape on every side, its cut of seek, its slide between two boxes, its way around a blocked goal, its stop before a goal within the clearance, and two agents head-on integrated; a reciprocal crowd with relative guards at 200 and 1600 steps per second up to millimetre speeds. Built again as `kinetra_scaling_motion_relative` with the rounding guards relative and unscaled. [scaling.h](scaling.h) holds the shared factors, checks and the build's `ToleranceMode` |
| **Experiments** | | |
| [runner_tests.cpp](runner_tests.cpp) | `kinetra_runner` | The runs of an experiment in matrix order and its filters, results independent of 1 to 200 threads, every run once, a throwing run reported after every thread stopped and the first in order |
| [statistics_tests.cpp](statistics_tests.cpp) | `kinetra_statistics` | Descriptions, paired summaries, `d_z`, the rule of three, the stratified bootstrap and its interval and p-value against [statistics_reference.py](statistics_reference.py), the same interval per seed, zero spread, one pair, too few pairs, empty input, equivalence, Holm |
| **Tick parts** | | |
| [pipeline_tests.cpp](pipeline_tests.cpp) | `kinetra_pipeline` | Order, state between ticks, switches, the hook, a throwing system, `Every` and its phase, `SystemTimes` on a hand-stepped clock |
| [diagnostic_record_tests.cpp](diagnostic_record_tests.cpp) | `kinetra_diagnostic_record` | Choices, fills, current state, handles and index keys; `RefillDiagnostics` through nine choices while paused, bit for bit against a tick that recorded everything |
| [state_machine_tests.cpp](state_machine_tests.cpp) | `kinetra_state_machine` | Visits, hooks and their order, fresh data per change, `Memory`, changes during a visit, states that throw, copies |
| [events_tests.cpp](events_tests.cpp) | `kinetra_events` | `EventLog` order and recording; `ContactTracker` starts and ends, against i4sim's sorted search over a seeded run |
| **View and input** (header-only, headless) | | |
| [presentation_tests.cpp](presentation_tests.cpp) | `kinetra_presentation` | HUD text, zoom, frame times, debug rows and `DebugSetter`, the inspector, debug arrows at every zoom, trails |
| [layer_set_tests.cpp](layer_set_tests.cpp) | `kinetra_layer_set` | `LayerSet` selection and parts, `add_layer_rows` |
| [label_stack_tests.cpp](label_stack_tests.cpp) | `kinetra_label_stack` | `LabelStack` placement, at screen size and moved and scaled |
| [synthetic_input_tests.cpp](synthetic_input_tests.cpp) | `kinetra_synthetic_input` | `SyntheticInput` keys, buttons, pointer, wheel, text and lost focus |
| **Runtime build** (`KINETRA_BUILD_RUNTIME`, window-free) | | |
| [launcher_tests.cpp](launcher_tests.cpp) | `kinetra_launcher` | Menu paging, the error panel, `SessionHost` transitions, debug actions and rows, typed numbers |
| [settings_view_tests.cpp](settings_view_tests.cpp) | `kinetra_settings_view` | Settings overlay layout, rows, help sections, capture and actions |
| **Graphics** (`KINETRA_TEST_GRAPHICS`, label `graphics`) | | |
| [runtime_tests.cpp](runtime_tests.cpp) | `kinetra_engine_graphics` | Input against `SyntheticInput`, rendering and resize in a real OpenGL context, frame timing, debug drawing at two zooms, `run_session` and `run_launcher` |
| [consumer/](consumer/) (separate project) | none | Public headers and CMake source integration ([external consumer](#external-consumer)) |

## Execution

```mermaid
flowchart LR
    Configure[Configure with BUILD_TESTING] --> Build[Build test executables]
    Build --> CTest[Run CTest]
    CTest --> Simulation[Simulation and presentation suites, always]
    CTest --> Launcher[Launcher and settings suites, with KINETRA_BUILD_RUNTIME]
    CTest --> Graphics[Graphics suite, with KINETRA_TEST_GRAPHICS]
    Consumer[Configure tests/consumer separately] --> Public[Build and run the consumer]
```

*Takeaway:* which suites exist depends on the configure options; the consumer is never part of CTest.

The root [CMakeLists.txt](../CMakeLists.txt) registers the suites when `BUILD_TESTING` is on, each with `kinetra_add_doctest` (one CTest entry per case, label `unit` plus any `LABELS`). The graphics suite needs an OpenGL context; the `graphics` preset provides a software one. Commands and presets are in [development](../docs/development.md); which suites a change needs is in the [impact table](../tools/verify/impact.md).

## External consumer

[consumer/](consumer/) is a standalone CMake project that adds Kinetra from `KINETRA_SOURCE` with `add_subdirectory`, turns Kinetra's own tests off, and links only the public targets: `Kinetra::Simulation` and `Kinetra::Experiment`, and with `CONSUMER_GRAPHICS=ON` also `Kinetra::Runtime` and `Kinetra::Launcher`. It proves that an application outside the repository can build against `include/kinetra/` and the `Kinetra::` targets. [main.cpp](consumer/main.cpp) exercises most public mechanisms, from geometry to a layer set's menu rows; it never opens a window, so it does not replace the graphics suite.

CI runs it on every pull request that changes more than documentation. Run it yourself when you change a public header, a target or a link dependency ([external consumers](../docs/development.md#external-consumers)).

## Adding a suite

1. Write the cases in `tests/<topic>_tests.cpp` with doctest; [traffic_tests.cpp](traffic_tests.cpp) is the reference and [writing a doctest suite](../docs/testing.md#writing-a-doctest-suite) explains the rules.
2. Register it in the root `CMakeLists.txt` with `kinetra_add_doctest(<target> PREFIX <prefix> SOURCES tests/<topic>_tests.cpp LIBRARIES <Kinetra target>)`, inside the block that matches the build it needs.
3. Add a row to the [test map](#test-map), and the suite to the rows of the [impact table](../tools/verify/impact.md) whose files it exercises; `tools/tests/test_impact_table.py` names them.
