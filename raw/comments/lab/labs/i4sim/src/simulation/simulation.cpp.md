# Comments of labs/i4sim/src/simulation/simulation.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/simulation.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 32

````cpp
// Recording is opt-in (record_events); Kinetra's log records from the start.
````

Before: `log_.stop();`

## Line 51

````cpp
// Every mover stands at its parking place now: one that can reach no processing goal
````

Before: `std::vector<Vec2> goals;`

## Line 52

````cpp
// past the others has an enclosed parking place.
````

Before: `std::vector<Vec2> goals;`

## Line 73

````cpp
// The first tick whose end reaches the cap. Without a change of step the product is exact
````

Before: `const double remaining = (blueprint_.time_cap - time_at_step_change_) * motion_.steps_per_second;`

## Line 74

````cpp
// for the bundled caps (50 s * 200 = 10,000); the tolerance keeps a cap that a change of
````

Before: `const double remaining = (blueprint_.time_cap - time_at_step_change_) * motion_.steps_per_second;`

## Line 75

````cpp
// step left a rounding error short of a whole step from costing one more tick.
````

Before: `const double remaining = (blueprint_.time_cap - time_at_step_change_) * motion_.steps_per_second;`

## Line 94

````cpp
// A speed per step this small or large is no factory; it also keeps the conversions finite.
````

Before: `if (!(step.speed > 0) || !(step.acceleration_limit > 0) || !std::isfinite(step.speed) ||`

## Line 98

````cpp
// Only these two settings change what a route is. Replanning for any other change sent
````

Before: `const bool heatmap_changes = settings.heatmap != motion_.heatmap;`

## Line 99

````cpp
// movers onto routes planned from mid-aisle with the heatmap of that moment, sometimes
````

Before: `const bool heatmap_changes = settings.heatmap != motion_.heatmap;`

## Line 100

````cpp
// head-on into others, and reset the progress that lets a stuck mover replan.
````

Before: `const bool heatmap_changes = settings.heatmap != motion_.heatmap;`

## Line 120

````cpp
// Each mover keeps its velocity in millimeters per second: per step it scales with the
````

Before: `time_at_step_change_ = time();`

## Line 121

````cpp
// step's length, its acceleration with the square. The time run so far stays, and
````

Before: `time_at_step_change_ = time();`

## Line 122

````cpp
// counts of steps go on counting (see Simulation::configure_motion).
````

Before: `time_at_step_change_ = time();`

## Line 130

````cpp
// Drawing blends from the start of the last tick, which the change does not move.
````

Before: `settle_previous_positions();`

## Line 135

````cpp
// The tick refreshes the heatmap every `heatmap_period_seconds`; only switching it on or off
````

Before: `if (heatmap_changes)`

## Line 136

````cpp
// needs the new weights now.
````

Before: `if (heatmap_changes)`

## Line 149

````cpp
// Setting the same goal again replans the route but keeps its origin. A recovery
````

Before: `const auto goal = m.goal_source;`

## Line 150

````cpp
// detour ends with recovery: a mover keeping one would skip its own obstruction
````

Before: `const auto goal = m.goal_source;`

## Line 151

````cpp
// replanning, and nothing else would free it.
````

Before: `const auto goal = m.goal_source;`

## Line 179

````cpp
// The new clock starts with no accumulated time; blending from the last tick's start
````

Before: `settle_previous_positions();`

## Line 180

````cpp
// would draw the movers a tick back.
````

Before: `settle_previous_positions();`

## Line 195

````cpp
// Only the mode the run state allows: a single tick steps a paused run, and the running
````

Before: `const bool allowed = mode == kinetra::RunMode::single_tick ? state_ == RunState::paused`

## Line 196

````cpp
// mode runs a running one.
````

Before: `const bool allowed = mode == kinetra::RunMode::single_tick ? state_ == RunState::paused`

## Line 202

````cpp
// A slower speed is a lower rate with the same tick length. The rate starts its blend
````

Before: `const double rate = double(ups_) * speed;`

## Line 203

````cpp
// anew, so drawing starts from the current positions, as a new UPS does.
````

Before: `const double rate = double(ups_) * speed;`

## Line 210

````cpp
// The first running frame after a pause aligns previous positions with the current ones,
````

Before: `if (run_.resumed())`

## Line 211

````cpp
// so drawing does not step back behind the state shown.
````

Before: `if (run_.resumed())`

## Line 219

````cpp
// A frame without a tick, above all a paused one, may have chosen another mover or a
````

Before: `motion_step_.refill_steering(fleet_.movers);`

## Line 220

````cpp
// layer: the forces and aids then follow from the last tick's steering.
````

Before: `motion_step_.refill_steering(fleet_.movers);`

## Line 282

````cpp
// One product at most per `generation_seconds`, on the first step of each such period.
````

Before: `if (workload_ && (ticks_ - 1) % step_.generation == 0)`

## Line 292

````cpp
// Observe the completed tick, at the same point as the batch benchmark.
````

Before: `stalls_.observe(fleet_, step_, ticks_, log_);`

## Line 295

````cpp
// Waiting by displacement, as FlowMetrics measures it: a mover with an active goal outside
````

Before: `const float final_approach = FlowLimits{}.arrival_distance * blueprint_.length_scale;`

## Line 296

````cpp
// its final approach expects progress.
````

Before: `const float final_approach = FlowLimits{}.arrival_distance * blueprint_.length_scale;`

## Line 385

````cpp
// As turning the setting off does: the grants end now, logged, instead of standing
````

Before: `if (index == motion_system::right_of_way)`

## Line 386

````cpp
// unseen until the system runs again.
````

Before: `if (index == motion_system::right_of_way)`

## Line 389

````cpp
// Only contact resolution updates `contacting`; off, a mover would show a contact forever.
````

Before: `if (index == motion_system::contacts)`

## Line 430

````cpp
// namespace i4sim
````
