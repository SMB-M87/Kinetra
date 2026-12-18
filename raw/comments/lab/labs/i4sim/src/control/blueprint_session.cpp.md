# Comments of labs/i4sim/src/control/blueprint_session.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/control/blueprint_session.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// How long a rejected command stays on screen, in seconds.
````

Before: `constexpr double message_seconds = 4;`

## Line 13

````cpp
// namespace
````

Before: `BlueprintSession::BlueprintSession(std::uint32_t seed, bool running, unsigned updates_per_second)`

## Line 23

````cpp
// Built aside, so a blueprint or scenario that fails leaves the loaded one intact.
````

Before: `Simulation next(load_blueprint(path), seed_);`

## Line 32

````cpp
// A scene's goals are set to be watched, so it plays at once; a floor waits for RUN.
````

Before: `awaiting_start_ = !(start_running_ || scenario_);`

## Line 36

````cpp
// A close_later() request was for the blueprint this load replaced.
````

Before: `close_requested_ = false;`

## Line 68

````cpp
// The saved pause state belonged to this simulation; the next one starts fresh.
````

Before: `modal_pause_ = {};`

## Line 85

````cpp
// Only a change: resuming would drop a tick queued for this frame.
````

Before: `if (time_.paused() != paused)`

## Line 92

````cpp
// A finished simulation ignores both and stays finished. A run to a tick (the agent
````

Before: `if (time_.paused() && !time_.running_to())`

## Line 93

````cpp
// channel's run-to) runs, though the run counts as paused until it stops there.
````

Before: `if (time_.paused() && !time_.running_to())`

## Line 154

````cpp
// Like the motion settings, the systems switched off in the debug menu stay off, so a
````

Before: `for (std::size_t system = 0; system < detail::MotionPipeline::size; ++system)`

## Line 155

````cpp
// replayed scene does not switch them back on unasked.
````

Before: `for (std::size_t system = 0; system < detail::MotionPipeline::size; ++system)`

## Line 162

````cpp
// Replay the scene with the motion settings in use, so a changed setting can be
````

Before: `auto replay = *scenario_;`

## Line 163

````cpp
// compared against the original run.
````

Before: `auto replay = *scenario_;`

## Line 169

````cpp
// A partly applied scene is not the scene; close the blueprint with the cause,
````

Before: `close();`

## Line 170

````cpp
// as a failed load leaves none.
````

Before: `close();`

## Line 177

````cpp
// Only restart() makes a paused rebuild wait for RUN; a scheduled replay of a paused
````

Before: `awaiting_start_ = false;`

## Line 178

````cpp
// scene keeps the pause the operator chose.
````

Before: `awaiting_start_ = false;`

## Line 184

````cpp
// A scene restarts as it loads: running. A floor waits for RUN again.
````

Before: `rebuild(scenario_.has_value());`

## Line 193

````cpp
// A scheduled replay keeps the show's run state.
````

Before: `rebuild(simulation_->running());`

## Line 200

````cpp
// A run to a tick (the agent channel's run-to) stops there: no frame runs past it.
````

Before: `const auto before = simulation_->ticks();`

## Line 207

````cpp
// namespace i4sim
````
