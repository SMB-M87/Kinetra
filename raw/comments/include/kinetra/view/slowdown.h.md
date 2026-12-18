# Comments of include/kinetra/view/slowdown.h

Raw material, not published: the comments removed from `include/kinetra/view/slowdown.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// A run that slows to a stop (SMB-M87/Kinetra-Lab#476): the rate of a run falls from full to
````

Before: `#include <cmath>`

## Line 3

````cpp
// zero over a length of real time, then the picture holds still for a while before whatever
````

Before: `#include <cmath>`

## Line 4

````cpp
// comes next, such as an end screen. An engine mechanism without a game rule, next to
````

Before: `#include <cmath>`

## Line 5

````cpp
// TimeControl: the application decides when it starts and how long it lasts.
````

Before: `#include <cmath>`

## Line 12

````cpp
/// A slow-down to a stop: over `length` seconds of real time the factor on a run's rate falls
````

Before: `class Slowdown {`

## Line 13

````cpp
/// from 1 to 0 as `(1 - t / length)²`, so `length / 3` seconds of the run pass in all; then the
````

Before: `class Slowdown {`

## Line 14

````cpp
/// run stands still for `hold` seconds more, after which done() is true. A `length` of zero
````

Before: `class Slowdown {`

## Line 15

````cpp
/// stops the run at once, as a calm mode (reduced motion) wants.
````

Before: `class Slowdown {`

## Line 16

````cpp
///
````

Before: `class Slowdown {`

## Line 17

````cpp
/// Each frame the application advances it by the frame's real seconds and multiplies the run's
````

Before: `class Slowdown {`

## Line 18

````cpp
/// rate by rate_factor(); while frozen() it runs no ticks at all, since a RunClock takes no rate
````

Before: `class Slowdown {`

## Line 19

````cpp
/// of zero (`if (slow.frozen()) mode = RunMode::paused; else clock.follow_rate(base *
````

Before: `class Slowdown {`

## Line 20

````cpp
/// slow.rate_factor());`). The functions that take `elapsed` answer for any real time since
````

Before: `class Slowdown {`

## Line 21

````cpp
/// start() without the slow-down's own clock, for tests and for callers that keep their own.
````

Before: `class Slowdown {`

## Line 22

````cpp
/// Headless and deterministic: it reads no clock of its own.
````

Before: `class Slowdown {`

## Line 25

````cpp
/// A slow-down of `length` seconds followed by a hold of `hold` seconds, not yet started.
````

Before: `Slowdown(double length, double hold) : length_(length), hold_(hold) {`

## Line 26

````cpp
/// Throws std::invalid_argument for a negative or non-finite `length` or `hold`.
````

Before: `Slowdown(double length, double hold) : length_(length), hold_(hold) {`

## Line 35

````cpp
/// Starts the slow-down now: elapsed() goes back to zero. Starting again restarts it.
````

Before: `void start() {`

## Line 40

````cpp
/// Whether start() was called.
````

Before: `bool started() const { return started_; }`

## Line 42

````cpp
/// Adds `real_seconds` of real time once started; before start() and for a negative or
````

Before: `void advance(double real_seconds) {`

## Line 43

````cpp
/// non-finite amount it does nothing.
````

Before: `void advance(double real_seconds) {`

## Line 48

````cpp
/// Real seconds since start(); zero before it.
````

Before: `double elapsed() const { return elapsed_; }`

## Line 51

````cpp
/// The factor on the run's rate `elapsed` real seconds after the start: 1 at the start and
````

Before: `double rate_factor(double elapsed) const {`

## Line 52

````cpp
/// before it, `(1 - elapsed / length)²` while slowing, and 0 from `length` on (at once for a
````

Before: `double rate_factor(double elapsed) const {`

## Line 53

````cpp
/// length of zero).
````

Before: `double rate_factor(double elapsed) const {`

## Line 62

````cpp
/// rate_factor() at elapsed(); 1 before start().
````

Before: `double rate_factor() const { return started_ ? rate_factor(elapsed_) : 1; }`

## Line 65

````cpp
/// Seconds of the run that pass in the first `elapsed` real seconds: the integral of
````

Before: `double run_seconds(double elapsed) const {`

## Line 66

````cpp
/// rate_factor(), `length / 3 × (1 - (1 - elapsed / length)³)`, at most `length / 3`.
````

Before: `double run_seconds(double elapsed) const {`

## Line 76

````cpp
/// Whether the run stands still `elapsed` real seconds after the start: from `length` on.
````

Before: `bool frozen(double elapsed) const { return elapsed >= length_; }`

## Line 78

````cpp
/// frozen() at elapsed(); false before start().
````

Before: `bool frozen() const { return started_ && frozen(elapsed_); }`

## Line 81

````cpp
/// Whether the slow-down and its hold are over `elapsed` real seconds after the start: from
````

Before: `bool done(double elapsed) const { return elapsed >= length_ + hold_; }`

## Line 82

````cpp
/// `length + hold` on.
````

Before: `bool done(double elapsed) const { return elapsed >= length_ + hold_; }`

## Line 84

````cpp
/// done() at elapsed(); false before start().
````

Before: `bool done() const { return started_ && done(elapsed_); }`

## Line 93

````cpp
// namespace kinetra
````
