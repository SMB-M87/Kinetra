# Comments of include/kinetra/view/frame_rate.h

Raw material, not published: the comments removed from `include/kinetra/view/frame_rate.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The FPS row of a debug menu and the frame pacing it asks of the Runtime. Headless: an
````

Before: `#include <kinetra/view/debug_menu.h>`

## Line 3

````cpp
// application's logic layer owns the setting and builds its row with the other rows; the
````

Before: `#include <kinetra/view/debug_menu.h>`

## Line 4

````cpp
// presentation hands it the Runtime's pacer once per frame.
````

Before: `#include <kinetra/view/debug_menu.h>`

## Line 15

````cpp
/// How a FrameRateSetting asks the Runtime to space frames.
````

Before: `enum class FrameRateMode {`

## Line 17

````cpp
/// Presenting waits for the display (FramePacer::vsync).
````

Before: `vsync,`

## Line 19

````cpp
/// The frame limiter aims for FrameRateSetting::limit() frames per second.
````

Before: `limit,`

## Line 21

````cpp
/// Frames come as fast as they are drawn.
````

Before: `uncapped,`

## Line 25

````cpp
/// A session's FPS setting: one debug-menu row, and the calls of the Runtime's FramePacer that
````

Before: `class FrameRateSetting {`

## Line 26

````cpp
/// carry it out.
````

Before: `class FrameRateSetting {`

## Line 27

````cpp
///
````

Before: `class FrameRateSetting {`

## Line 28

````cpp
/// The rows of a debug menu are built and run in a session's advance(), often by headless
````

Before: `class FrameRateSetting {`

## Line 29

````cpp
/// logic, where the Runtime is out of reach, so the row only changes this object; apply(),
````

Before: `class FrameRateSetting {`

## Line 30

````cpp
/// called once per drawn frame, passes a change on. The runtime outlives sessions and owns the pacing, so the
````

Before: `class FrameRateSetting {`

## Line 31

````cpp
/// first apply() reads what it does instead: a session opened from a launcher keeps the choice of the one
````

Before: `class FrameRateSetting {`

## Line 32

````cpp
/// before it, and a host that switched the limit off (a capture tool) keeps it off. Not
````

Before: `class FrameRateSetting {`

## Line 33

````cpp
/// copyable, because the row refers to it.
````

Before: `class FrameRateSetting {`

## Line 36

````cpp
/// Lowest and highest frame limit, as FramePacer::frame_limit accepts them.
````

Before: `static constexpr std::uint64_t slowest = 1, fastest = 1000;`

## Line 38

````cpp
/// Frames per second a tick budget assumes when frames are uncapped: a frame that takes
````

Before: `static constexpr double uncapped_rate = 60;`

## Line 39

````cpp
/// longer than this to simulate would make the window feel slow.
````

Before: `static constexpr double uncapped_rate = 60;`

## Line 46

````cpp
/// The FPS row: its value is VSYNC, the limit, or UNCAPPED. A click on the label moves to
````

Before: `DebugEntry entry(int depth = 1) {`

## Line 47

````cpp
/// the next of VSYNC, the limit and UNCAPPED; `[-]` and `[+]` halve and double the limit,
````

Before: `DebugEntry entry(int depth = 1) {`

## Line 48

````cpp
/// and a number typed over the row sets it (see debug_rate), each switching to the limit.
````

Before: `DebugEntry entry(int depth = 1) {`

## Line 74

````cpp
/// What the row asks for.
````

Before: `FrameRateMode mode() const { return mode_; }`

## Line 76

````cpp
/// Frames per second of the limit, also while another mode is chosen.
````

Before: `std::uint64_t limit() const { return limit_; }`

## Line 79

````cpp
/// Call once per drawn frame with the Runtime's pacer (Runtime::pacer()), before drawing.
````

Before: `template <class Pacer> void apply(Pacer &pacer) {`

## Line 80

````cpp
/// The first call reads the pacer's pacing; later calls pass a changed mode or limit on.
````

Before: `template <class Pacer> void apply(Pacer &pacer) {`

## Line 81

````cpp
/// Where the platform refuses VSync, or refuses to stop it, the setting follows what the
````

Before: `template <class Pacer> void apply(Pacer &pacer) {`

## Line 82

````cpp
/// pacer does. A template only so that this header needs no window: `Pacer` is
````

Before: `template <class Pacer> void apply(Pacer &pacer) {`

## Line 83

````cpp
/// kinetra::FramePacer, or a stand-in with its calls in a test.
````

Before: `template <class Pacer> void apply(Pacer &pacer) {`

## Line 104

````cpp
/// Seconds between frames at the last apply(): the time a frame may spend, and so the
````

Before: `double interval() const { return interval_; }`

## Line 105

````cpp
/// share of it a tick budget can use. 1/uncapped_rate before the first apply() and while
````

Before: `double interval() const { return interval_; }`

## Line 106

````cpp
/// frames are uncapped.
````

Before: `double interval() const { return interval_; }`

## Line 116

````cpp
// namespace kinetra
````
