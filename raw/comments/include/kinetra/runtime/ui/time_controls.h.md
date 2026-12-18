# Comments of include/kinetra/runtime/ui/time_controls.h

Raw material, not published: the comments removed from `include/kinetra/runtime/ui/time_controls.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The buttons that hold a run's time: pause and play, one tick, and slow motion showing its
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 3

````cpp
// factor. They act on a TimeControl (view/time_control.h), the state an application keeps next
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 4

````cpp
// to its RunClock; the keys for the same actions are the application's own bindings. The kit
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 5

````cpp
// widget time_controls() draws them in any rectangle of a Frame, from the helpers here, so they
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 6

````cpp
// look alike wherever they show. A tap presses them as a click does.
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 19

````cpp
// namespace kinetra
````

Before: `namespace kinetra::ui {`

## Line 23

````cpp
/// One of the time-control buttons, in their order from the left; `none` for no button.
````

Before: `enum class TimeButton {`

## Line 25

````cpp
/// Pause while running, play while paused: TimeControl::toggle_pause().
````

Before: `pause,`

## Line 27

````cpp
/// One tick, which also pauses: TimeControl::request_step().
````

Before: `step,`

## Line 29

````cpp
/// Slow motion, showing the current factor: TimeControl::cycle_speed().
````

Before: `speed,`

## Line 33

````cpp
/// Number of TimeButton values that are a button.
````

Before: `inline constexpr std::size_t time_button_count = 3;`

## Line 36

````cpp
/// Applies a press on `button` to `time`; `none` changes nothing.
````

Before: `constexpr void apply(TimeButton button, TimeControl &time) {`

## Line 53

````cpp
/// The explain cards of the three buttons, by id; an empty id is a button without a card.
````

Before: `struct TimeControlCards {`

## Line 58

````cpp
/// Where time_controls() puts its buttons in `rect`, indexed by TimeButton: pause and one tick
````

Before: `constexpr std::array<Rect, time_button_count> time_button_rects(Rect rect, float gap) {`

## Line 59

````cpp
/// as squares as tall as `rect`, slow motion over the rest, `gap` pixels apart. A rectangle too
````

Before: `constexpr std::array<Rect, time_button_count> time_button_rects(Rect rect, float gap) {`

## Line 60

````cpp
/// narrow for all three cuts them from the right, down to zero width.
````

Before: `constexpr std::array<Rect, time_button_count> time_button_rects(Rect rect, float gap) {`

## Line 77

````cpp
/// Draws `button` over `rect` as it shows for `time`: pause or play by TimeControl::paused(),
````

Before: `void draw_time_button(Runtime &runtime, const Theme &theme, Rect rect, TimeButton button,`

## Line 78

````cpp
/// the step icon, or TimeControl::speed_label(); in `theme`'s control frame, `lit` the look
````

Before: `void draw_time_button(Runtime &runtime, const Theme &theme, Rect rect, TimeButton button,`

## Line 79

````cpp
/// under the pointer. Draws nothing for `none`. time_controls() draws with it.
````

Before: `void draw_time_button(Runtime &runtime, const Theme &theme, Rect rect, TimeButton button,`

## Line 83

````cpp
/// Pause and play, one tick and slow motion in `rect` (time_button_rects(), the theme's gap
````

Before: `TimeButton time_controls(Frame &frame, Rect rect, TimeControl &time, const TimeControlCards &cards = {});`

## Line 84

````cpp
/// apart). A press on a button applies it to `time` and returns it, once per press, as
````

Before: `TimeButton time_controls(Frame &frame, Rect rect, TimeControl &time, const TimeControlCards &cards = {});`

## Line 85

````cpp
/// button() does; returns `none` on other frames. The buttons draw after the press, so a
````

Before: `TimeButton time_controls(Frame &frame, Rect rect, TimeControl &time, const TimeControlCards &cards = {});`

## Line 86

````cpp
/// press on pause shows play on the same frame. Each button registers its card from `cards`.
````

Before: `TimeButton time_controls(Frame &frame, Rect rect, TimeControl &time, const TimeControlCards &cards = {});`

## Line 89

````cpp
// namespace kinetra::ui
````
