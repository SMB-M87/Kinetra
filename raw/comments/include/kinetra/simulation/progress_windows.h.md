# Comments of include/kinetra/simulation/progress_windows.h

Raw material, not published: the comments removed from `include/kinetra/simulation/progress_windows.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// Tuning of ProgressWindows. There are no defaults: they are the caller's rule of what
````

Before: `struct ProgressWindowSettings {`

## Line 15

````cpp
/// counts as waiting (i4sim's are 0.1 s and 1 mm).
````

Before: `struct ProgressWindowSettings {`

## Line 17

````cpp
/// Length T of a window, in seconds of simulated time. Positive and finite.
````

Before: `double window;`

## Line 19

````cpp
/// Net displacement over a window at or below which the window counts as waiting, in
````

Before: `float distance;`

## Line 20

````cpp
/// world units: a speed of `distance / window`. Nonnegative and finite.
````

Before: `float distance;`

## Line 24

````cpp
/// One agent as ProgressWindows sees it after a tick.
````

Before: `struct ProgressSample {`

## Line 26

````cpp
/// The agent's position, in world units. Finite.
````

Before: `Vec2 position;`

## Line 28

````cpp
/// The goal it heads for. A window in which it changes does not count. Finite.
````

Before: `Vec2 destination;`

## Line 30

````cpp
/// Whether the caller expects the agent to progress toward `destination` in this tick: by
````

Before: `bool expects_progress{};`

## Line 31

````cpp
/// i4sim's rule, it has an active goal, is not held and is farther than the arrival
````

Before: `bool expects_progress{};`

## Line 32

````cpp
/// distance from it. A window with a tick in which it is false does not count.
````

Before: `bool expects_progress{};`

## Line 36

````cpp
/// Measures waiting by net displacement over fixed windows of simulated time, so that the
````

Before: `class ProgressWindows {`

## Line 37

````cpp
/// measure holds at every step: it reads positions at fixed times, never a tick's velocity.
````

Before: `class ProgressWindows {`

## Line 38

````cpp
///
````

Before: `class ProgressWindows {`

## Line 39

````cpp
/// Time is cut into windows `[k * window, (k + 1) * window)`. A window opens at the first
````

Before: `class ProgressWindows {`

## Line 40

````cpp
/// observation at or after its start and closes at the first observation at or after its end;
````

Before: `class ProgressWindows {`

## Line 41

````cpp
/// a step that does not divide the window gives windows one tick longer or shorter, and a
````

Before: `class ProgressWindows {`

## Line 42

````cpp
/// time within a billionth of a window of a boundary counts as on it, so that `tick / rate`
````

Before: `class ProgressWindows {`

## Line 43

````cpp
/// rounded below a boundary does not move it by a tick. A window counts as waiting for an
````

Before: `class ProgressWindows {`

## Line 44

````cpp
/// agent when, at every observation from its opening to before its close, the agent expected
````

Before: `class ProgressWindows {`

## Line 45

````cpp
/// progress and kept the destination it had at the opening, and its position at the close
````

Before: `class ProgressWindows {`

## Line 46

````cpp
/// lies within `distance` of its position at the opening. Net displacement, not path length:
````

Before: `class ProgressWindows {`

## Line 47

````cpp
/// an oscillation in place counts as waiting. A window whose conditions break partway does
````

Before: `class ProgressWindows {`

## Line 48

````cpp
/// not count, so a wait shorter than a window is not seen, and neither is a window that was
````

Before: `class ProgressWindows {`

## Line 49

````cpp
/// already open when the agent's observation began.
````

Before: `class ProgressWindows {`

## Line 50

````cpp
///
````

Before: `class ProgressWindows {`

## Line 51

````cpp
/// Agent indices are positions in the span of an observation; a span shorter than the last
````

Before: `class ProgressWindows {`

## Line 52

````cpp
/// one ends the observation of the indices it leaves out, and an index that comes back starts
````

Before: `class ProgressWindows {`

## Line 53

````cpp
/// afresh. The counts per index restart with it; the totals keep every window counted.
````

Before: `class ProgressWindows {`

## Line 54

````cpp
/// Results are deterministic for the same inputs. A copy observes on independently. Not
````

Before: `class ProgressWindows {`

## Line 55

````cpp
/// thread-safe.
````

Before: `class ProgressWindows {`

## Line 58

````cpp
/// Throws std::invalid_argument for settings outside their documented ranges.
````

Before: `explicit ProgressWindows(const ProgressWindowSettings &settings);`

## Line 61

````cpp
/// Observes the agents after a tick at simulated time `now`, in seconds, which must not
````

Before: `void observe(std::span<const ProgressSample> agents, double now);`

## Line 62

````cpp
/// decrease between calls; computed as `tick / rate`, not summed step by step, so that
````

Before: `void observe(std::span<const ProgressSample> agents, double now);`

## Line 63

````cpp
/// a boundary falls on the tick it should. Throws std::invalid_argument before changing
````

Before: `void observe(std::span<const ProgressSample> agents, double now);`

## Line 64

````cpp
/// anything for a nonfinite or decreasing `now` and for a sample with a nonfinite
````

Before: `void observe(std::span<const ProgressSample> agents, double now);`

## Line 65

````cpp
/// position or destination.
````

Before: `void observe(std::span<const ProgressSample> agents, double now);`

## Line 68

````cpp
/// Windows of `agent` that counted as waiting since its observation began.
````

Before: `std::uint64_t waiting_windows(std::size_t agent) const;`

## Line 70

````cpp
/// Consecutive windows of `agent` that counted as waiting, up to the last that closed:
````

Before: `std::uint64_t current_waiting_windows(std::size_t agent) const;`

## Line 71

````cpp
/// zero when that one did not count. Its current wait is this times the window.
````

Before: `std::uint64_t current_waiting_windows(std::size_t agent) const;`

## Line 73

````cpp
/// Windows that counted as waiting, over every agent ever observed.
````

Before: `std::uint64_t total_waiting_windows() const { return total_; }`

## Line 75

````cpp
/// The total in agent-seconds: `total_waiting_windows() * window`.
````

Before: `double waiting_seconds() const { return static_cast<double>(total_) * settings_.window; }`

## Line 77

````cpp
/// Agents observed in the last observation.
````

Before: `std::size_t agents() const { return tracks_.size(); }`

## Line 80

````cpp
/// Ends every observation and resets the counts and the total, as a new instance.
````

Before: `void clear();`

## Line 83

````cpp
/// Writes the state that changes while running to `out` (state_text.h); the rules it was
````

Before: `void store_state(StateWriter &out) const;`

## Line 84

````cpp
/// built with are not part of it.
````

Before: `void store_state(StateWriter &out) const;`

## Line 86

````cpp
/// Reads what store_state() wrote into an object built with the same rules, after which it
````

Before: `void restore_state(StateReader &in);`

## Line 87

````cpp
/// behaves as the stored one did. Throws std::runtime_error for text it did not write.
````

Before: `void restore_state(StateReader &in);`

## Line 91

````cpp
/// The window of one agent that is open now.
````

Before: `struct Track {`

## Line 94

````cpp
/// Whether every observation of the window so far met its conditions; false for a
````

Before: `bool holds{};`

## Line 95

````cpp
/// window that opened before the agent's observation began.
````

Before: `bool holds{};`

## Line 99

````cpp
/// The index of the window that holds time `now`.
````

Before: `std::int64_t window_of(double now) const;`

## Line 101

````cpp
/// Whether `now`, in window `index`, is at that window's start.
````

Before: `bool at_start(double now, std::int64_t index) const;`

## Line 103

````cpp
/// Checks a track's agent at an observation within its open window.
````

Before: `static bool keeps_conditions(const Track &track, const ProgressSample &sample);`

## Line 105

````cpp
/// Closes the agent's open window with the observation at `sample`, counting it when it
````

Before: `void roll(Track &track, const ProgressSample &sample);`

## Line 106

````cpp
/// held, and opens the next one there.
````

Before: `void roll(Track &track, const ProgressSample &sample);`

## Line 111

````cpp
/// The window and time of the last observation; nothing before the first.
````

Before: `std::optional<std::int64_t> window_;`

## Line 116

````cpp
// namespace kinetra
````
