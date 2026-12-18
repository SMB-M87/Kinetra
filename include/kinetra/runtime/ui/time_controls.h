#pragma once

#include <kinetra/runtime/ui/frame.h>
#include <kinetra/view/time_control.h>
#include <kinetra/view/ui/layout.h>
#include <kinetra/view/ui/theme.h>

#include <array>
#include <cstddef>
#include <string_view>

namespace kinetra {
class Runtime;
}

namespace kinetra::ui {

enum class TimeButton {
    pause,
    step,
    speed,
    none,
};
inline constexpr std::size_t time_button_count = 3;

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

struct TimeControlCards {
    std::string_view pause{}, step{}, speed{};
};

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

void draw_time_button(Runtime &runtime, const Theme &theme, Rect rect, TimeButton button,
                      const TimeControl &time, float scale, bool lit);

TimeButton time_controls(Frame &frame, Rect rect, TimeControl &time, const TimeControlCards &cards = {});

}
