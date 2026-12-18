# Comments of include/kinetra/view/timing.h

Raw material, not published: the comments removed from `include/kinetra/view/timing.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// Measures how often something happens per second, over fixed windows of elapsed time.
````

Before: `class RateCounter {`

## Line 18

````cpp
///
````

Before: `class RateCounter {`

## Line 19

````cpp
/// Frame, update and decision counters use it for statistics overlays: count() the events,
````

Before: `class RateCounter {`

## Line 20

````cpp
/// advance() by the frame's elapsed seconds, and read rate(). The rate changes once per
````

Before: `class RateCounter {`

## Line 21

````cpp
/// window, so the displayed number stays readable. Throws std::invalid_argument for a
````

Before: `class RateCounter {`

## Line 22

````cpp
/// window that is not finite and positive, or for negative or non-finite elapsed time.
````

Before: `class RateCounter {`

## Line 25

````cpp
/// `window`: seconds per measurement window.
````

Before: `explicit RateCounter(double window = 0.5) : window_(window) {`

## Line 30

````cpp
/// Counts `events` events in the current window.
````

Before: `void count(int events = 1) { events_ += events; }`

## Line 32

````cpp
/// Adds elapsed seconds; when the window is full, publishes events per second and
````

Before: `void advance(double elapsed) {`

## Line 33

````cpp
/// starts a new window.
````

Before: `void advance(double elapsed) {`

## Line 44

````cpp
/// Events per second over the last complete window; zero before the first one.
````

Before: `double rate() const { return rate_; }`

## Line 52

````cpp
/// The durations of the most recent frames, for a frame-time graph.
````

Before: `class FrameTimes {`

## Line 53

````cpp
///
````

Before: `class FrameTimes {`

## Line 54

````cpp
/// Holds the last `capacity` values in a ring; older ones are dropped. Runtime records the
````

Before: `class FrameTimes {`

## Line 55

````cpp
/// time between successive presented frames, so a stall anywhere (simulation, drawing,
````

Before: `class FrameTimes {`

## Line 56

````cpp
/// driver or compositor) shows as one long frame.
````

Before: `class FrameTimes {`

## Line 59

````cpp
/// Frames kept: four seconds at 60 frames per second.
````

Before: `static constexpr std::size_t capacity = 240;`

## Line 61

````cpp
/// Adds one frame of `seconds`. Throws std::invalid_argument for negative or non-finite
````

Before: `void record(double seconds) {`

## Line 62

````cpp
/// time.
````

Before: `void record(double seconds) {`

## Line 72

````cpp
/// Number of frames held, at most capacity.
````

Before: `std::size_t size() const { return size_; }`

## Line 74

````cpp
/// Frame `index` in seconds, oldest first. Throws std::out_of_range when index >= size().
````

Before: `double operator[](std::size_t index) const {`

## Line 80

````cpp
/// Mean of the frames held, in seconds; zero when empty.
````

Before: `double average() const {`

## Line 87

````cpp
/// Longest frame held, in seconds; zero when empty.
````

Before: `double worst() const {`

## Line 100

````cpp
/// Decides until when a frame must wait, to pace frames without VSync.
````

Before: `class FrameLimiter {`

## Line 101

````cpp
///
````

Before: `class FrameLimiter {`

## Line 102

````cpp
/// Times are seconds on any monotonic clock. Deadlines advance by one interval, so the
````

Before: `class FrameLimiter {`

## Line 103

````cpp
/// average rate is exact and a wait that ends late is made up by the next one. A frame that
````

Before: `class FrameLimiter {`

## Line 104

````cpp
/// comes more than one interval after its deadline starts a new series, so a stall is not
````

Before: `class FrameLimiter {`

## Line 105

````cpp
/// followed by a burst of short frames.
````

Before: `class FrameLimiter {`

## Line 108

````cpp
/// `interval`: seconds between frames. Throws std::invalid_argument unless it is finite
````

Before: `explicit FrameLimiter(double interval) : interval_(interval) {`

## Line 109

````cpp
/// and positive.
````

Before: `explicit FrameLimiter(double interval) : interval_(interval) {`

## Line 114

````cpp
/// Seconds between frames.
````

Before: `double interval() const { return interval_; }`

## Line 116

````cpp
/// Call when a frame is finished at time `now`. Returns the time to wait until before
````

Before: `double next(double now) {`

## Line 117

````cpp
/// starting the next frame: `now` when the frame is on time or late, a later time when
````

Before: `double next(double now) {`

## Line 118

````cpp
/// it is early. Throws std::invalid_argument for a non-finite time.
````

Before: `double next(double now) {`

## Line 131

````cpp
/// Forgets the series; the next frame starts a new one. For a pause in presenting.
````

Before: `void reset() { started_ = false; }`

## Line 139

````cpp
/// Runs `advance`, the ticks of one frame, and records in `budget` the ticks it returns and
````

Before: `template <std::invocable Advance> std::uint64_t timed_ticks(TickBudget &budget, Advance &&advance) {`

## Line 140

````cpp
/// the wall-clock time it took, which decides how many ticks the next frame may run
````

Before: `template <std::invocable Advance> std::uint64_t timed_ticks(TickBudget &budget, Advance &&advance) {`

## Line 141

````cpp
/// (TickBudget::ticks). Returns the ticks. The clock it reads is the session's: no simulation
````

Before: `template <std::invocable Advance> std::uint64_t timed_ticks(TickBudget &budget, Advance &&advance) {`

## Line 142

````cpp
/// decision depends on it.
````

Before: `template <std::invocable Advance> std::uint64_t timed_ticks(TickBudget &budget, Advance &&advance) {`

## Line 150

````cpp
// namespace kinetra
````
