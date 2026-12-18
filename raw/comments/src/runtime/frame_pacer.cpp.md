# Comments of src/runtime/frame_pacer.cpp

Raw material, not published: the comments removed from `src/runtime/frame_pacer.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// How long before a frame deadline the limiter stops sleeping and polls the clock instead.
````

Before: `constexpr auto limiter_poll_margin = std::chrono::microseconds(1500);`

## Line 13

````cpp
/// A sleep ends up to a scheduler tick late; the last stretch is waited out with yields,
````

Before: `constexpr auto limiter_poll_margin = std::chrono::microseconds(1500);`

## Line 14

````cpp
/// which costs far less than busy-waiting the whole interval.
````

Before: `constexpr auto limiter_poll_margin = std::chrono::microseconds(1500);`

## Line 17

````cpp
/// Blocks until `deadline` on the steady clock.
````

Before: `void wait_until(std::chrono::steady_clock::time_point deadline) {`

## Line 24

````cpp
// namespace
````

Before: `FramePacer::FramePacer(bool waits_for_display, double refresh_interval)`

## Line 45

````cpp
// Measured after the swap and the limiter return, so a blocking VSync, a stalled
````

Before: `const auto now = Clock::now();`

## Line 46

````cpp
// compositor and the limiter's wait all count.
````

Before: `const auto now = Clock::now();`

## Line 60

````cpp
// A series that was interrupted must not judge the first frame after it as late.
````

Before: `if (limited && !limit_frames_)`

## Line 81

````cpp
// namespace kinetra::detail
````

Before: `namespace kinetra {`

## Line 84

````cpp
// The public face of the pacer (Runtime::pacer()): passes each call to the internal pacer,
````

Before: `FramePacing FramePacer::pacing() const {`

## Line 85

````cpp
// and asks the window for VSync.
````

Before: `FramePacing FramePacer::pacing() const {`

## Line 121

````cpp
// namespace kinetra
````
