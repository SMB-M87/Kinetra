# Comments of include/kinetra/runtime/frame_pacer.h

Raw material, not published: the comments removed from `include/kinetra/runtime/frame_pacer.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The frame pacing part of a Runtime (Runtime::pacer()): what spaces the frames that the
````

Before: `#include <kinetra/view/timing.h>`

## Line 3

````cpp
// Runtime's end() presents, and how long they took.
````

Before: `#include <kinetra/view/timing.h>`

## Line 13

````cpp
// namespace detail
````

Before: `enum class FramePacing {`

## Line 15

````cpp
/// What spaces the frames Runtime::end() presents.
````

Before: `enum class FramePacing {`

## Line 17

````cpp
/// The platform accepted a swap interval: presenting waits for the display.
````

Before: `vsync,`

## Line 19

````cpp
/// No swap interval is available; end() waits until one refresh interval has passed
````

Before: `limited,`

## Line 20

````cpp
/// since the previous frame.
````

Before: `limited,`

## Line 22

````cpp
/// No swap interval and no waiting: frames are presented as fast as they are drawn.
````

Before: `uncapped,`

## Line 26

````cpp
/// The frame pacing of one Runtime, reached through Runtime::pacer(): VSync, the frame
````

Before: `class FramePacer {`

## Line 27

````cpp
/// limiter that spaces frames without it, and the time between presented frames. The
````

Before: `class FramePacer {`

## Line 28

````cpp
/// window opens with VSync where the platform has it.
````

Before: `class FramePacer {`

## Line 29

````cpp
///
````

Before: `class FramePacer {`

## Line 30

````cpp
/// The Runtime owns it; the reference stays valid for the Runtime's lifetime. Main thread
````

Before: `class FramePacer {`

## Line 31

````cpp
/// only, like the Runtime. Not copyable.
````

Before: `class FramePacer {`

## Line 37

````cpp
/// What spaces the frames: `vsync` while the platform accepts a swap interval (from the
````

Before: `FramePacing pacing() const;`

## Line 38

````cpp
/// window's opening, until vsync(false)); otherwise `limited`, or `uncapped` after
````

Before: `FramePacing pacing() const;`

## Line 39

````cpp
/// limit_frames(false).
````

Before: `FramePacing pacing() const;`

## Line 41

````cpp
/// Asks the platform to wait for the display when presenting (true), or not to (false),
````

Before: `bool vsync(bool on);`

## Line 42

````cpp
/// and returns whether it now waits. Without VSync, the frame limiter or its absence
````

Before: `bool vsync(bool on);`

## Line 43

````cpp
/// spaces the frames as limit_frames() chose.
````

Before: `bool vsync(bool on);`

## Line 45

````cpp
/// Chooses between `limited` (true, the default) and `uncapped` on a platform without
````

Before: `void limit_frames(bool limited);`

## Line 46

````cpp
/// VSync; does nothing where presenting already waits for the display. An application
````

Before: `void limit_frames(bool limited);`

## Line 47

````cpp
/// that renders frames for a file rather than for a viewer switches the limit off.
````

Before: `void limit_frames(bool limited);`

## Line 49

````cpp
/// Seconds between frames that end() aims for: one over the refresh rate of the window's
````

Before: `double frame_interval() const;`

## Line 50

````cpp
/// display when it was opened, 1/60 when that is unknown, until frame_limit() sets
````

Before: `double frame_interval() const;`

## Line 51

````cpp
/// another; under VSync always the display's. Without a limit (`uncapped`) frames come as
````

Before: `double frame_interval() const;`

## Line 52

````cpp
/// fast as they are drawn, and this is the interval a limit would keep.
````

Before: `double frame_interval() const;`

## Line 54

````cpp
/// Makes the frame limiter aim for `frames_per_second`, from 1 to 1000. It paces frames
````

Before: `void frame_limit(double frames_per_second);`

## Line 55

````cpp
/// only while pacing() is `limited`: switch VSync off for a limit above or below the
````

Before: `void frame_limit(double frames_per_second);`

## Line 56

````cpp
/// display's rate. Throws std::invalid_argument outside that range.
````

Before: `void frame_limit(double frames_per_second);`

## Line 58

````cpp
/// Seconds between refreshes of the window's display when it was opened, 1/60 when that is
````

Before: `double refresh_interval() const;`

## Line 59

````cpp
/// unknown: what VSync spaces frames by, whatever frame_limit() set.
````

Before: `double refresh_interval() const;`

## Line 61

````cpp
/// Wall-clock time between the last presented frames, oldest first, from the Runtime's
````

Before: `const FrameTimes &frame_times() const;`

## Line 62

````cpp
/// second end() on. With VSync or the frame limiter this is the display's refresh
````

Before: `const FrameTimes &frame_times() const;`

## Line 63

````cpp
/// interval; a longer entry is a frame that reached the screen late. After
````

Before: `const FrameTimes &frame_times() const;`

## Line 64

````cpp
/// fix_frame_times(seconds), every new entry is `seconds`. The reference stays valid for
````

Before: `const FrameTimes &frame_times() const;`

## Line 65

````cpp
/// the Runtime's lifetime.
````

Before: `const FrameTimes &frame_times() const;`

## Line 67

````cpp
/// Makes end() record `seconds` in frame_times() for every frame instead of the measured
````

Before: `void fix_frame_times(std::optional<double> seconds);`

## Line 68

````cpp
/// time, or measure again for std::nullopt, the default. For a program that renders frames
````

Before: `void fix_frame_times(std::optional<double> seconds);`

## Line 69

````cpp
/// into files: each of its frames stands for one display refresh, not for the time it took
````

Before: `void fix_frame_times(std::optional<double> seconds);`

## Line 70

````cpp
/// to draw, and a measured graph would differ on every run. Pacing does not change; entries
````

Before: `void fix_frame_times(std::optional<double> seconds);`

## Line 71

````cpp
/// already recorded stay. Throws std::invalid_argument for a negative or non-finite time.
````

Before: `void fix_frame_times(std::optional<double> seconds);`

## Line 76

````cpp
/// Paces with `pacer` and asks `window` for VSync, both owned by the Runtime, which
````

Before: `FramePacer(detail::FramePacer &pacer, detail::Window &window) : pacer_(pacer), window_(window) {}`

## Line 77

````cpp
/// outlive this.
````

Before: `FramePacer(detail::FramePacer &pacer, detail::Window &window) : pacer_(pacer), window_(window) {}`

## Line 83

````cpp
// namespace kinetra
````
