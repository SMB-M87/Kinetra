# How the simulation library is tested

How do you know that a ball does not pass through a wall, that a search finds the best move, or that a crowd never gets stuck? There are 55 test suites that check such things, without a window and most of them in a moment. This page tells which suite guards what, so that you know which to run after a change and where a new case belongs.

## Table of contents

- [Running them](#running-them)
- [Bodies and collisions](#bodies-and-collisions)
- [Finding and dividing space](#finding-and-dividing-space)
- [Routes](#routes)
- [Steering and avoiding](#steering-and-avoiding)
- [Agents among each other](#agents-among-each-other)
- [Searching a game](#searching-a-game)
- [The tick and stored state](#the-tick-and-stored-state)
- [Agreements the suites rely on](#agreements-the-suites-rely-on)

[Simulation](Engine-simulation) · [Documentation index](Home)

## Running them

```sh
cmake --workflow --preset headless                     # build and run every simulation suite
ctest --preset dev -R '^kinetra_(navigation|weighted)'  # one area, after cmake --build --preset dev
```

Four habits return in many suites, so they are not repeated below:

- A clever method is compared with the **plain one** on many random cases. A fast search for the shortest route, for example, against one that tries everything.
- Scenes run at **several scales** and away from the origin, and must give the same bits.
- **Wrong input** must throw and change nothing.
- Some results are **recorded**, so a change of a single bit shows up.

[Core tests](Tools-tests) tells how to add a suite. Long runs and real crowds are tested in Kinetra-Lab.

## Bodies and collisions

[kinetra_behavior](https://github.com/SMB-M87/Kinetra/blob/main/tests/simulation_tests.cpp) is the oldest and broadest suite: vectors, angles, bodies, `steer`, the grids, the clocks, chance, and a run with 400 bodies that must stay stable. If you do not know where to begin, run this one.

- **The shapes.** [kinetra_polygons](https://github.com/SMB-M87/Kinetra/blob/main/tests/polygon_tests.cpp) checks which polygons are accepted and how they touch and settle. [kinetra_geometry](https://github.com/SMB-M87/Kinetra/blob/main/tests/geometry_tests.cpp) compares distances with brute force and the depth of 100,000 random overlaps with that of `collide`, and lets a thin box spin quickly against a wall: with the rotational sweep nothing gets through, without it something does.
- **The sweeps.** [kinetra_sweeps](https://github.com/SMB-M87/Kinetra/blob/main/tests/sweep_tests.cpp) follows circles, [kinetra_translation_sweeps](https://github.com/SMB-M87/Kinetra/blob/main/tests/translation_sweep_tests.cpp) every pair of shapes, and [kinetra_moving_contacts](https://github.com/SMB-M87/Kinetra/blob/main/tests/moving_contact_tests.cpp) two bodies that both move, up to the point where the event budget runs out.
- **The bounce.** [kinetra_contact_response](https://github.com/SMB-M87/Kinetra/blob/main/tests/contact_response_tests.cpp) checks that an elastic collision loses no momentum or energy.
- **The world.** [kinetra_world_handles](https://github.com/SMB-M87/Kinetra/blob/main/tests/world_handles_tests.cpp) guards removing and reusing, [kinetra_world_sleep](https://github.com/SMB-M87/Kinetra/blob/main/tests/world_sleep_tests.cpp) that a sleeper stays the same to the bit.
- **In 3D.** [kinetra_solid3](https://github.com/SMB-M87/Kinetra/blob/main/tests/solid3_tests.cpp) compares the distance to each solid shape with a dense sampling of its surface, and looks for a gap between a bowl and its deck. [kinetra_solid_scene](https://github.com/SMB-M87/Kinetra/blob/main/tests/solid_scene_tests.cpp) compares a scene with checking every solid, and shoots balls and rays at a thin rail that they must never pass. [kinetra_quaternion](https://github.com/SMB-M87/Kinetra/blob/main/tests/quaternion_tests.cpp) covers turning, blending and an arm that reaches. [kinetra_surface_mesh](https://github.com/SMB-M87/Kinetra/blob/main/tests/surface_mesh_tests.cpp) checks that the [mesh of a shape](Engine-ui-camera-views-meshes) is closed and lies on the surface the physics uses, and compares the light of the sky with a far finer count of directions.
- **On four wheels.** [kinetra_rolling_body](https://github.com/SMB-M87/Kinetra/blob/main/tests/rolling_body_tests.cpp) compares the [rolling body](Engine-math-physics-rolling-body) with slopes and turning circles computed by hand, bounds the height it loses in a bowl and gains from nothing, starts bodies inside solids to see them come out, and stores rides halfway. The slow [kinetra_rolling_body_property](https://github.com/SMB-M87/Kinetra/blob/main/tests/rolling_body_property_tests.cpp) sends 10,000 random rides through a park: none may end inside the concrete.
- **Moves with a gap.** [kinetra_box_moves](https://github.com/SMB-M87/Kinetra/blob/main/tests/box_move_tests.cpp) runs thousands of random scenes with one and two moving boxes.

[kinetra_convergence](https://github.com/SMB-M87/Kinetra/blob/main/tests/convergence_tests.cpp) measures the error of [moving in steps](Engine-math-physics-integration): half the step must give about half the error. It also holds a set of difficult encounters for `steer`, several taken from i4sim: no turning back and forth, no steering into a corner, no endless dance in a corridor.

## Finding and dividing space

[kinetra_broad_phase](https://github.com/SMB-M87/Kinetra/blob/main/tests/broad_phase_tests.cpp) checks that the classes that remember the last tick return exactly what the plain calculation does. [kinetra_point_index](https://github.com/SMB-M87/Kinetra/blob/main/tests/point_index_tests.cpp) and [kinetra_clusters](https://github.com/SMB-M87/Kinetra/blob/main/tests/clusters_tests.cpp) cover neighbors and groups of points.

[kinetra_cell_grid](https://github.com/SMB-M87/Kinetra/blob/main/tests/cell_grid_tests.cpp) guards that spreading never changes the total, and [kinetra_chunk_cache](https://github.com/SMB-M87/Kinetra/blob/main/tests/chunk_cache_tests.cpp) that chunks appear and disappear at the right moment.

[kinetra_ridge_lines](https://github.com/SMB-M87/Kinetra/blob/main/tests/ridge_lines_tests.cpp) covers the lines found in a grid: strips, crossings, rings and patches in many directions, and how far one changed square reaches. It also compares three networks with a recorded fingerprint.

## Routes

- **Planning.** [kinetra_navigation](https://github.com/SMB-M87/Kinetra/blob/main/tests/navigation_tests.cpp) covers circles between obstacles, [kinetra_weighted_navigation](https://github.com/SMB-M87/Kinetra/blob/main/tests/weighted_navigation_tests.cpp) boxes on a grid with busy cells, and also `priority_steer`.
- **Around boxes.** [kinetra_box_route](https://github.com/SMB-M87/Kinetra/blob/main/tests/box_route_tests.cpp) checks the detours past other boxes.
- **With time.** [kinetra_reservations](https://github.com/SMB-M87/Kinetra/blob/main/tests/reservations_tests.cpp) plans whole fleets on random maps and then checks, by another method, that no two ever come too close. [Its second file](https://github.com/SMB-M87/Kinetra/blob/main/tests/reservation_table_tests.cpp) compares each route with that of a plain, slow search, and a table that went through many changes with a new one. [Its third](https://github.com/SMB-M87/Kinetra/blob/main/tests/reservation_ties_tests.cpp) turns and renumbers random scenes, and by travel the route must stay the same.
- **Toward one goal.** [kinetra_distance_field](https://github.com/SMB-M87/Kinetra/blob/main/tests/distance_field_tests.cpp) follows the flow from every cell and must arrive.
- **Following.** [kinetra_route_follower](https://github.com/SMB-M87/Kinetra/blob/main/tests/route_follower_tests.cpp) covers starting, planning again and arriving, [kinetra_path_smoothing](https://github.com/SMB-M87/Kinetra/blob/main/tests/path_smoothing_tests.cpp) that a smoothed route never cuts through a wall.

## Steering and avoiding

[kinetra_avoidance](https://github.com/SMB-M87/Kinetra/blob/main/tests/avoidance_tests.cpp) tests agents that give way to each other as circles, [kinetra_avoidance_shapes](https://github.com/SMB-M87/Kinetra/blob/main/tests/avoidance_shape_tests.cpp) as tilted boxes and mixed pairs, and [kinetra_reciprocal_steering](https://github.com/SMB-M87/Kinetra/blob/main/tests/reciprocal_steering_tests.cpp) the combination with a goal.

The promise that two agents *never* come too close has two suites. [kinetra_avoidance_guarantee](https://github.com/SMB-M87/Kinetra/blob/main/tests/avoidance_guarantee_tests.cpp) holds the separate cases. It also has deliberate faults: with each of them two agents must collide, or the test would prove nothing. [kinetra_avoidance_guarantee_property](https://github.com/SMB-M87/Kinetra/blob/main/tests/avoidance_guarantee_property_tests.cpp) computes a million updates of random crowds. It has the label `slow`: about 2 seconds per case in Release and 20 in Debug. It also requires that the crowd keeps moving, since standing still is safe too.

[kinetra_flocking](https://github.com/SMB-M87/Kinetra/blob/main/tests/flocking_tests.cpp), [kinetra_slot_tracking](https://github.com/SMB-M87/Kinetra/blob/main/tests/slot_tracking_tests.cpp) and [kinetra_heading_body](https://github.com/SMB-M87/Kinetra/blob/main/tests/heading_body_tests.cpp) cover flocks, places in a formation, and bodies that have to turn.

## Agents among each other

- **In a corridor.** [kinetra_passing_coordinator](https://github.com/SMB-M87/Kinetra/blob/main/tests/passing_coordinator_tests.cpp) covers two that meet, [kinetra_make_way](https://github.com/SMB-M87/Kinetra/blob/main/tests/make_way_tests.cpp) one that steps aside and comes back, [kinetra_right_of_way](https://github.com/SMB-M87/Kinetra/blob/main/tests/right_of_way_tests.cpp) who goes first.
- **Standing still.** [kinetra_stall_detector](https://github.com/SMB-M87/Kinetra/blob/main/tests/stall_detector_tests.cpp) and [kinetra_progress_windows](https://github.com/SMB-M87/Kinetra/blob/main/tests/progress_windows_tests.cpp) check when an agent counts as stuck. Swaying back and forth is waiting; slowly creeping on is not.
- **At a crossing.** [kinetra_traffic](https://github.com/SMB-M87/Kinetra/blob/main/tests/traffic_tests.cpp) guards the order of the queue.
- **As a group.** [kinetra_graph](https://github.com/SMB-M87/Kinetra/blob/main/tests/graph_tests.cpp) finds circles of agents that wait for each other, [kinetra_assignment](https://github.com/SMB-M87/Kinetra/blob/main/tests/assignment_tests.cpp) the cheapest division of work.

## Searching a game

[kinetra_game_search](https://github.com/SMB-M87/Kinetra/blob/main/tests/game_search_tests.cpp) compares alpha-beta with trying everything, on random games, Nim and tic-tac-toe, and a search in slices with the same search in one go. [kinetra_monte_carlo_search](https://github.com/SMB-M87/Kinetra/blob/main/tests/monte_carlo_search_tests.cpp) checks that sampling finds the same move, also where the average is misleading. [kinetra_pursuit_game](https://github.com/SMB-M87/Kinetra/blob/main/tests/pursuit_game_tests.cpp) checks that searching forward and solving backward agree.

## The tick and stored state

- **The order.** [kinetra_pipeline](https://github.com/SMB-M87/Kinetra/blob/main/tests/pipeline_tests.cpp), [kinetra_state_machine](https://github.com/SMB-M87/Kinetra/blob/main/tests/state_machine_tests.cpp) and [kinetra_events](https://github.com/SMB-M87/Kinetra/blob/main/tests/events_tests.cpp) cover the [parts of a tick](Engine-simulation-tick), including what happens when one throws.
- **Looking inside.** [kinetra_diagnostic_record](https://github.com/SMB-M87/Kinetra/blob/main/tests/diagnostic_record_tests.cpp) covers arrows in a paused simulation, [kinetra_log](https://github.com/SMB-M87/Kinetra/blob/main/tests/log_tests.cpp) the run log.
- **Storing.** [kinetra_snapshot](https://github.com/SMB-M87/Kinetra/blob/main/tests/snapshot_tests.cpp) covers fingerprints and snapshots. [kinetra_state](https://github.com/SMB-M87/Kinetra/blob/main/tests/state_tests.cpp) stores each mechanism halfway, restores it, and lets it go on. [kinetra_random](https://github.com/SMB-M87/Kinetra/blob/main/tests/random_tests.cpp) checks that a [stored generator](Engine-simulation-determinism#storing-a-generator) has the same words on every standard library and draws on alike.
- **Scaling.** [kinetra_scaling_bodies](https://github.com/SMB-M87/Kinetra/blob/main/tests/scaling_bodies_tests.cpp) and [kinetra_scaling_motion](https://github.com/SMB-M87/Kinetra/blob/main/tests/scaling_motion_tests.cpp) compare the bits of a [scaled scene](Engine-simulation-scaling). Each is built a second time, with `_relative` behind its name, for the derived tolerances.

## Agreements the suites rely on

Some expected values look odd until you know the reason.

**About numbers.** Scenes at two scales use fractions such as 0.25 and 0.375, which a float holds exactly; otherwise a tie would stop being one. The float nearest to a quarter turn is not exactly a quarter turn, so a turned body does not point exactly up.

**About edges.** A position on a border belongs to the cell or chunk after it, and below the origin the numbers go negative. A view that ends on a border therefore includes the next chunk.

**About order.** Which of two simultaneous contacts goes first follows from the order of the bodies. A faster index must keep that order. Lengths of a route are added up in order as well, or the last bit changes.

**About the clocks.** A clock remembers the part of a tick it still owes. At 100 ticks per second, 0.016 seconds gives one tick and keeps 0.6. A pause does not change that debt.

**About measuring an error.** The "true" course of a run is one with steps 64 times as fine. The order of the error is only visible with steps below a sixteenth of the time constant.
