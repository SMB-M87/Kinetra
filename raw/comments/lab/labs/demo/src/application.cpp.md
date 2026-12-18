# Comments of labs/demo/src/application.cpp

Raw material, not published: the comments removed from `labs/demo/src/application.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// The frame's click as the world gets it. A teleport needs the ghost camera, which turns
````

Before: `std::optional<PointerCommand> world_pointer(const FrameCommands &commands) {`

## Line 13

````cpp
/// every other click but clear_selection into a teleport; none without a click.
````

Before: `std::optional<PointerCommand> world_pointer(const FrameCommands &commands) {`

## Line 23

````cpp
// namespace
````

Before: `Application::Application(int agent_count, std::uint32_t seed, Scenario scenario)`

## Line 37

````cpp
// Debug Mode gates gravity in every scene but Gravity and a file with its props, whose
````

Before: `const bool falls = gravity_ && (debug_mode || falls_alone_);`

## Line 38

````cpp
// shapes fall without it.
````

Before: `const bool falls = gravity_ && (debug_mode || falls_alone_);`

## Line 56

````cpp
// Keep floating-point coordinates inside the terrain and spatial-grid limits.
````

Before: `camera.position.x = std::clamp(camera.position.x, -100000.f, 100000.f);`

## Line 98

````cpp
// Both are corners of chunks, so the difference is exact; a zero component keeps its
````

Before: `const kinetra::Vec2 offset = before - after;`

## Line 99

````cpp
// axis, as the simulation's parts do.
````

Before: `const kinetra::Vec2 offset = before - after;`

## Line 114

````cpp
// Simulated seconds of the drawn poses: between the last two ticks by the share of the
````

Before: `const double time =`

## Line 115

````cpp
// next, or the last tick itself while paused, when presented_pose() is exact.
````

Before: `const double time =`

## Line 124

````cpp
// The ghost camera wins over the lock; without a selected agent the lock waits.
````

Before: `camera_target_ = camera_locked_ && !ghost ? simulation_.selected_body() : std::nullopt;`

## Line 132

````cpp
// Only the last tick is drawn between, so only it needs snapshots.
````

Before: `const bool drawn = i == steps - 1;`

## Line 155

````cpp
// A click may select another agent, end the selection or teleport the player.
````

Before: `choose_camera_target(ghost);`

## Line 160

````cpp
// Only the simulation runs at the UPS, slowed by the speed; the camera above keeps real
````

Before: `const double rate = time_.rate(double(commands.ups));`

## Line 161

````cpp
// time. No time passes while paused, so resuming cannot replay paused time, and a new rate
````

Before: `const double rate = time_.rate(double(commands.ups));`

## Line 162

````cpp
// starts from the last tick. The tick's length stays, so slow motion shows the same ticks
````

Before: `const double rate = time_.rate(double(commands.ups));`

## Line 163

````cpp
// in more frames.
````

Before: `const double rate = time_.rate(double(commands.ups));`

## Line 167

````cpp
// A run to a tick (the agent channel's run-to) stops there: no frame runs past it.
````

Before: `const auto steps = run_.advance(elapsed, time_.limit(commands.tick_limit), time_.mode());`

## Line 170

````cpp
// Snapshots from before a pause would draw the first running frames behind the state
````

Before: `if (run_.resumed() || rate_changed)`

## Line 171

````cpp
// shown while paused, and those from before a change of rate, which starts the blend from
````

Before: `if (run_.resumed() || rate_changed)`

## Line 172

````cpp
// zero, a tick behind; start from the current state instead.
````

Before: `if (run_.resumed() || rate_changed)`

## Line 176

````cpp
// A frame without a tick, above all a paused one, may have chosen another agent or turned
````

Before: `simulation_.refill_record();`

## Line 177

````cpp
// a layer on: the record then follows from the last tick's steering.
````

Before: `simulation_.refill_record();`

## Line 179

````cpp
// A tick can let the selected agent go.
````

Before: `choose_camera_target(ghost);`

## Line 187

````cpp
// A paused simulation shows the exact state of every body.
````

Before: `if (time_.paused()) {`

## Line 195

````cpp
// namespace demo
````
