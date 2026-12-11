#pragma once
// The buttons that hold a run's time: pause and play, one tick, and slow motion showing its
// factor. They act on a TimeControl (view/time_control.h), the state an application keeps next
// to its RunClock; the keys for the same actions are the application's own bindings. The kit
// widget time_controls() draws them in any rectangle of a Frame; SettingsOverlay
// (runtime/settings_view.h) draws the same buttons on its toolbar, from the same helpers here,
// so they look alike wherever they show. A tap presses them as a click does.

#include <kinetra/runtime/ui/frame.h>
#include <kinetra/view/time_control.h>
#include <kinetra/view/ui/layout.h>
#include <kinetra/view/ui/theme.h>

#include <array>
#include <cstddef>
#include <string_view>

namespace kinetra {
class Runtime;
} // namespace kinetra

namespace kinetra::ui {

/// One of the time-control buttons, in their order from the left; `none` for no button.
enum class TimeButton {
    /// Pause while running, play while paused: TimeControl::toggle_pause().
    pause,
    /// One tick, which also pauses: TimeControl::request_step().
    step,
    /// Slow motion, showing the current factor: TimeControl::cycle_speed().
    speed,
    none,
};
/// Number of TimeButton values that are a button.
inline constexpr std::size_t time_button_count = 3;

/// Applies a press on `button` to `time`; `none` changes nothing.
constexpr void apply(TimeButton button, TimeControl &time) {
    switch (button) {
    case TimeButton::pause:
        time.toggle_pause();
        break;
    case TimeButton::step:
        time.request_step();
        break;
    case TimeButton::speed:
        time.cycle_speed();
        break;
    case TimeButton::none:
        break;
    }
}

/// The explain cards of the three buttons, by id; an empty id is a button without a card.
struct TimeControlCards {
    std::string_view pause{}, step{}, speed{};
};

/// Where time_controls() puts its buttons in `rect`, indexed by TimeButton: pause and one tick
/// as squares as tall as `rect`, slow motion over the rest, `gap` pixels apart. A rectangle too
/// narrow for all three cuts them from the right, down to zero width.
constexpr std::array<Rect, time_button_count> time_button_rects(Rect rect, float gap) {
    std::array<Rect, time_button_count> rects{};
    float left = rect.left();
    const float right = rect.right();
    const auto cut = [&](float width) {
        const float start = left < right ? left : right;
        const float end = start + width < right ? start + width : right;
        left = end + gap;
        return Rect{{start, rect.top()}, {end - start, rect.size.y}};
    };
    rects[0] = cut(rect.size.y);
    rects[1] = cut(rect.size.y);
    rects[2] = cut(right - left > 0 ? right - left : 0);
    return rects;
}

/// Draws `button` over `rect` as it shows for `time`: pause or play by TimeControl::paused(),
/// the step icon, or TimeControl::speed_label(); in `theme`'s control frame, `lit` the look
/// under the pointer. Draws nothing for `none`. time_controls() and the settings overlay's
/// toolbar draw with it.
void draw_time_button(Runtime &runtime, const Theme &theme, Rect rect, TimeButton button,
                      const TimeControl &time, float scale, bool lit);

/// Pause and play, one tick and slow motion in `rect` (time_button_rects(), the theme's gap
/// apart). A press on a button applies it to `time` and returns it, once per press, as
/// button() does; returns `none` on other frames. The buttons draw after the press, so a
/// press on pause shows play on the same frame. Each button registers its card from `cards`.
TimeButton time_controls(Frame &frame, Rect rect, TimeControl &time, const TimeControlCards &cards = {});

} // namespace kinetra::ui
