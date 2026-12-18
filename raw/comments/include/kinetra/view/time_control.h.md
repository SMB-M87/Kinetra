# Comments of include/kinetra/view/time_control.h

Raw material, not published: the comments removed from `include/kinetra/view/time_control.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// The user's hold on a run's time: whether it is paused, which ticks are queued while it is
````

Before: `class TimeControl {`

## Line 14

````cpp
/// paused, and how fast it runs as a fraction of the application's base rate.
````

Before: `class TimeControl {`

## Line 15

````cpp
///
````

Before: `class TimeControl {`

## Line 16

````cpp
/// Each frame asks mode() what it does and rate() how many ticks per second it runs, and
````

Before: `class TimeControl {`

## Line 17

````cpp
/// passes both to a RunClock (`clock.follow_rate(time.rate(base)); clock.advance(elapsed,
````

Before: `class TimeControl {`

## Line 18

````cpp
/// limit, time.mode())`). The speed is a factor on the rate, so the length of a tick stays and
````

Before: `class TimeControl {`

## Line 19

````cpp
/// a run at ¼ shows in four times the frames exactly the ticks a run at 1 shows. It never goes
````

Before: `class TimeControl {`

## Line 20

````cpp
/// above the base rate: a faster run is the application's own base rate. A ModalPause writes
````

Before: `class TimeControl {`

## Line 21

````cpp
/// the same paused state through set_paused(). Headless and deterministic: it reads no clock
````

Before: `class TimeControl {`

## Line 22

````cpp
/// and no input of its own.
````

Before: `class TimeControl {`

## Line 23

````cpp
///
````

Before: `class TimeControl {`

## Line 24

````cpp
/// A program steers it as a person does, and further (kinetra/control/interpreter.h): it
````

Before: `class TimeControl {`

## Line 25

````cpp
/// queues N single ticks (request_steps), or runs to a tick at the run's rate and pauses there
````

Before: `class TimeControl {`

## Line 26

````cpp
/// (run_to); every frame passes limit() to the clock and ran() what it ran, or a run_to() never
````

Before: `class TimeControl {`

## Line 27

````cpp
/// ends, because mode() says `running` until ran() counts its ticks off:
````

Before: `class TimeControl {`

## Line 28

````cpp
/// `const auto ticks = clock.advance(elapsed, time.limit(budget), time.mode()); time.ran(ticks);`.
````

Before: `class TimeControl {`

## Line 31

````cpp
/// The speeds, fastest first: halvings of the base rate.
````

Before: `static constexpr std::array<double, 4> speeds{1.0, 0.5, 0.25, 0.125};`

## Line 34

````cpp
/// Whether the run is paused. A queued tick still runs while paused.
````

Before: `bool paused() const { return paused_; }`

## Line 36

````cpp
/// Pauses or resumes. Resuming drops the queued ticks, also those of run_to(): the running
````

Before: `void set_paused(bool paused) {`

## Line 37

````cpp
/// frames take over. Pausing keeps them, so a ModalPause that writes its state each frame
````

Before: `void set_paused(bool paused) {`

## Line 38

````cpp
/// lets them run.
````

Before: `void set_paused(bool paused) {`

## Line 46

````cpp
/// Resumes a paused run and pauses a running one, as set_paused() does.
````

Before: `void toggle_pause() { set_paused(!paused_); }`

## Line 48

````cpp
/// Pauses and queues exactly one tick for the next mode(). A second request before that
````

Before: `void request_step() { request_steps(1); }`

## Line 49

````cpp
/// frame still queues one tick.
````

Before: `void request_step() { request_steps(1); }`

## Line 51

````cpp
/// Pauses and queues `count` ticks, one for each of the next `count` mode() calls, in
````

Before: `void request_steps(std::uint64_t count) {`

## Line 52

````cpp
/// place of what was queued; 0 empties the queue. So a person's step during an agent's
````

Before: `void request_steps(std::uint64_t count) {`

## Line 53

````cpp
/// `step 5` leaves one tick queued: the agent's answer still says 5, its `tick` the truth.
````

Before: `void request_steps(std::uint64_t count) {`

## Line 59

````cpp
/// From a run at tick `current`, runs the ticks up to `target` at the run's rate and pauses
````

Before: `void run_to(std::uint64_t current, std::uint64_t target) {`

## Line 60

````cpp
/// there: mode() says `running` while any are left, limit() keeps a frame from running
````

Before: `void run_to(std::uint64_t current, std::uint64_t target) {`

## Line 61

````cpp
/// past `target`, and ran() counts them off. Replaces what was queued; a `target` at or
````

Before: `void run_to(std::uint64_t current, std::uint64_t target) {`

## Line 62

````cpp
/// before `current` only pauses.
````

Before: `void run_to(std::uint64_t current, std::uint64_t target) {`

## Line 68

````cpp
/// Whether a tick is queued, by request_step(), request_steps() or run_to().
````

Before: `bool step_pending() const { return queued_ > 0; }`

## Line 70

````cpp
/// How many ticks are queued.
````

Before: `std::uint64_t steps_pending() const { return queued_; }`

## Line 72

````cpp
/// Whether run_to() has ticks left: the run counts as paused, yet runs at the rate. A
````

Before: `bool running_to() const { return to_tick_; }`

## Line 73

````cpp
/// simulation that keeps a running state of its own runs while this is true.
````

Before: `bool running_to() const { return to_tick_; }`

## Line 76

````cpp
/// What this frame does: `single_tick` for a tick queued by request_steps(), which it
````

Before: `RunMode mode() {`

## Line 77

````cpp
/// consumes; `running` while run_to() has ticks left; otherwise `paused` or `running`.
````

Before: `RunMode mode() {`

## Line 78

````cpp
/// Call it once per frame.
````

Before: `RunMode mode() {`

## Line 88

````cpp
/// The most ticks this frame may run, given the application's own `budget`: fewer while
````

Before: `std::uint64_t limit(std::uint64_t budget) const { return to_tick_ ? std::min(budget, queued_) : budget; }`

## Line 89

````cpp
/// run_to() has fewer left, else `budget`.
````

Before: `std::uint64_t limit(std::uint64_t budget) const { return to_tick_ ? std::min(budget, queued_) : budget; }`

## Line 91

````cpp
/// Counts off `ticks` that a frame ran toward run_to()'s target; once none are left the run
````

Before: `void ran(std::uint64_t ticks) {`

## Line 92

````cpp
/// stays paused. Does nothing otherwise.
````

Before: `void ran(std::uint64_t ticks) {`

## Line 99

````cpp
/// The ticks per second this frame runs at: `base_rate × speed()`. Checks nothing; a
````

Before: `double rate(double base_rate) const { return base_rate * speed(); }`

## Line 100

````cpp
/// RunClock throws for a rate that is not finite and positive.
````

Before: `double rate(double base_rate) const { return base_rate * speed(); }`

## Line 103

````cpp
/// The current factor on the base rate, one of `speeds`.
````

Before: `double speed() const { return speeds[index_]; }`

## Line 105

````cpp
/// Where speed() stands in `speeds`: 0 is the base rate.
````

Before: `std::size_t speed_index() const { return index_; }`

## Line 107

````cpp
/// The current speed as a short label for a button or a debug row: "1x", "1/2x", "1/4x"
````

Before: `std::string_view speed_label() const { return labels_[index_]; }`

## Line 108

````cpp
/// or "1/8x".
````

Before: `std::string_view speed_label() const { return labels_[index_]; }`

## Line 110

````cpp
/// Halves the speed; at the slowest it stays.
````

Before: `void slower() {`

## Line 115

````cpp
/// Doubles the speed; at the base rate it stays.
````

Before: `void faster() {`

## Line 120

````cpp
/// Halves the speed, and from the slowest goes back to the base rate: one key for all.
````

Before: `void cycle_speed() { index_ = (index_ + 1) % speeds.size(); }`

## Line 130

````cpp
// namespace kinetra
````
