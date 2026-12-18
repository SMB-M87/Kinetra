# Comments of include/kinetra/runtime/detail/frame_pacer.h

Raw material, not published: the comments removed from `include/kinetra/runtime/detail/frame_pacer.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Internal to Kinetra::Runtime: what spaces the frames a Runtime presents, and how long they
````

Before: `#include <kinetra/runtime/frame_pacer.h>`

## Line 3

````cpp
// take. No window and no OpenGL: the Runtime and kinetra::FramePacer tell the pacer what the
````

Before: `#include <kinetra/runtime/frame_pacer.h>`

## Line 4

````cpp
// platform accepted.
````

Before: `#include <kinetra/runtime/frame_pacer.h>`

## Line 13

````cpp
/// Spaces and times the frames of one Runtime: whether the display, the frame limiter or
````

Before: `class FramePacer {`

## Line 14

````cpp
/// nothing paces them, the limiter's wait after each presented frame, and the time between
````

Before: `class FramePacer {`

## Line 15

````cpp
/// presented frames. The contract of each function is that of the kinetra::FramePacer
````

Before: `class FramePacer {`

## Line 16

````cpp
/// function it serves (frame_pacer.h).
````

Before: `class FramePacer {`

## Line 19

````cpp
/// `waits_for_display`: whether presenting waits for the display, because the platform
````

Before: `FramePacer(bool waits_for_display, double refresh_interval);`

## Line 20

````cpp
/// accepted a swap interval. `refresh_interval`: seconds between refreshes of the
````

Before: `FramePacer(bool waits_for_display, double refresh_interval);`

## Line 21

````cpp
/// window's display, which the frame limiter starts with; finite and positive, or
````

Before: `FramePacer(bool waits_for_display, double refresh_interval);`

## Line 22

````cpp
/// std::invalid_argument is thrown.
````

Before: `FramePacer(bool waits_for_display, double refresh_interval);`

## Line 25

````cpp
/// What spaces the frames (kinetra::FramePacer::pacing).
````

Before: `FramePacing pacing() const;`

## Line 27

````cpp
/// Call directly after a frame was presented. While pacing() is `limited`, blocks until
````

Before: `void presented();`

## Line 28

````cpp
/// the limiter's deadline; then records the time since the previous call in
````

Before: `void presented();`

## Line 29

````cpp
/// frame_times(), or the fixed time, from the second call on.
````

Before: `void presented();`

## Line 32

````cpp
/// Whether presenting waits for the display, as the pacer was last told.
````

Before: `bool waits_for_display() const { return waits_for_display_; }`

## Line 34

````cpp
/// Tells the pacer what the platform answered to a request to wait for the display or to
````

Before: `void display_answered(bool waits_for_display);`

## Line 35

````cpp
/// stop waiting, and starts the limiter's series anew: it was paused while the display
````

Before: `void display_answered(bool waits_for_display);`

## Line 36

````cpp
/// spaced the frames.
````

Before: `void display_answered(bool waits_for_display);`

## Line 38

````cpp
/// Chooses between `limited` (true) and `uncapped` where the display does not pace
````

Before: `void limit_frames(bool limited);`

## Line 39

````cpp
/// (kinetra::FramePacer::limit_frames).
````

Before: `void limit_frames(bool limited);`

## Line 42

````cpp
/// Seconds between frames that the pacing aims for (kinetra::FramePacer::frame_interval).
````

Before: `double frame_interval() const;`

## Line 44

````cpp
/// Makes the limiter aim for `frames_per_second`, from 1 to 1000; throws
````

Before: `void frame_limit(double frames_per_second);`

## Line 45

````cpp
/// std::invalid_argument outside that range (kinetra::FramePacer::frame_limit).
````

Before: `void frame_limit(double frames_per_second);`

## Line 47

````cpp
/// Seconds between refreshes of the display, as given at construction.
````

Before: `double refresh_interval() const { return refresh_; }`

## Line 50

````cpp
/// Time between the presented frames, oldest first (kinetra::FramePacer::frame_times).
````

Before: `const FrameTimes &frame_times() const { return frame_times_; }`

## Line 52

````cpp
/// Records `seconds` for every frame instead of the measured time, or measures again for
````

Before: `void fix_frame_times(std::optional<double> seconds);`

## Line 53

````cpp
/// std::nullopt; throws std::invalid_argument for a negative or non-finite time
````

Before: `void fix_frame_times(std::optional<double> seconds);`

## Line 54

````cpp
/// (kinetra::FramePacer::fix_frame_times).
````

Before: `void fix_frame_times(std::optional<double> seconds);`

## Line 61

````cpp
/// What presented() records for a frame instead of the measured time; empty to measure.
````

Before: `std::optional<double> fixed_frame_time_;`

## Line 63

````cpp
/// When the previous frame was presented; empty before the first one.
````

Before: `std::optional<Clock::time_point> presented_;`

## Line 65

````cpp
/// Whether the platform accepted a swap interval, and whether the limiter replaces it
````

Before: `bool waits_for_display_, limit_frames_{true};`

## Line 66

````cpp
/// when it did not.
````

Before: `bool waits_for_display_, limit_frames_{true};`

## Line 68

````cpp
/// Paces frames while pacing() is `limited`; its times are seconds since `epoch_`.
````

Before: `FrameLimiter limiter_;`

## Line 70

````cpp
/// The display's refresh interval when the window was opened.
````

Before: `double refresh_;`

## Line 74

````cpp
// namespace kinetra::detail
````
