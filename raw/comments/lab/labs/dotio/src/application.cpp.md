# Comments of labs/dotio/src/application.cpp

Raw material, not published: the comments removed from `labs/dotio/src/application.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 32

````cpp
// A new world at the old one's address: the enemies and the state objects point at their
````

Before: `const AfterDeath after_death = simulation_->after_death();`

## Line 33

````cpp
// world, and callers keep a reference to it across frames. noexcept: a throw between the two
````

Before: `const AfterDeath after_death = simulation_->after_death();`

## Line 34

````cpp
// calls would leave no world there.
````

Before: `const AfterDeath after_death = simulation_->after_death();`

## Line 44

````cpp
// A fresh count to the enemies' next decision; the systems the viewer switched off stay off.
````

Before: `const GameTick before = tick_;`

## Line 117

````cpp
// The ZOOM row's steps are taken even outside debug mode, so none is left over for
````

Before: `kinetra::zoom(camera, commands.zoom_steps + zoom.take_steps(), debug ? debug_zoom_limits : zoom_limits);`

## Line 118

````cpp
// the frame that switches it on.
````

Before: `kinetra::zoom(camera, commands.zoom_steps + zoom.take_steps(), debug ? debug_zoom_limits : zoom_limits);`

## Line 128

````cpp
// Only the world runs at the UPS, slowed by the speed; the camera keeps real time. A new
````

Before: `const double rate = time_.rate(double(ups));`

## Line 129

````cpp
// rate starts from the last tick, and no time passes while paused. A single tick runs in a
````

Before: `const double rate = time_.rate(double(ups));`

## Line 130

````cpp
// paused world: exactly one, whatever time has passed. The tick's length stays, so slow
````

Before: `const double rate = time_.rate(double(ups));`

## Line 131

````cpp
// motion shows the same ticks in more frames.
````

Before: `const double rate = time_.rate(double(ups));`

## Line 135

````cpp
// The slow-down after a death scales the run's time; at zero the world stands still and a
````

Before: `const double factor = std::clamp(std::isfinite(run_factor) ? run_factor : 1.0, 0.0, 1.0);`

## Line 136

````cpp
// queued single step waits for the next round.
````

Before: `const double factor = std::clamp(std::isfinite(run_factor) ? run_factor : 1.0, 0.0, 1.0);`

## Line 139

````cpp
// A run to a tick (the agent channel's run-to) stops there: no frame runs past it.
````

Before: `const auto ran = run_.advance(elapsed * factor, time_.limit(tick_limit), mode);`

## Line 143

````cpp
// Lifecycle bounds do not shrink when the player zooms in, avoiding spawn churn.
````

Before: `simulation_->stream_enemies(center, {camera.viewport.x * 0.5f, camera.viewport.y * 0.5f},`

## Line 144

````cpp
// Legacy coordinates use 25 pixels per world unit: 0.9 * 25 / (2 * 2.5) = 4.5.
````

Before: `simulation_->stream_enemies(center, {camera.viewport.x * 0.5f, camera.viewport.y * 0.5f},`

## Line 151

````cpp
// Snapshots from before a pause would draw the first running frames behind the state
````

Before: `if (run_.resumed() || rate_changed)`

## Line 152

````cpp
// shown while paused, and those from before a change of rate, which starts the blend from
````

Before: `if (run_.resumed() || rate_changed)`

## Line 153

````cpp
// zero, a tick behind; start from the current state instead.
````

Before: `if (run_.resumed() || rate_changed)`

## Line 181

````cpp
// A death respawned the player and cleared the projectiles: nothing to blend.
````

Before: `if (simulation_->reset_count() != resets_before_tick)`

## Line 193

````cpp
// Drawn between the last two ticks: one tick back and the share of the next, or the last
````

Before: `trails_.update(debug && layers.shows(Layer::trail), *simulation_,`

## Line 194

````cpp
// tick itself while paused (interpolation() is one then).
````

Before: `trails_.update(debug && layers.shows(Layer::trail), *simulation_,`

## Line 218

````cpp
// namespace dotio
````
