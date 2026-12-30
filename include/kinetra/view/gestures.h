#pragma once
#include <kinetra/simulation/math.h>
#include <kinetra/view/input.h>
#include <kinetra/view/ui/density.h>

#include <cstddef>
#include <cstdint>
#include <optional>

namespace kinetra {

inline constexpr float min_touch_target = 44;

struct GestureThresholds {
    float tap_slop{min_touch_target / 3};
    float pinch_step{40};
    float click_slop{10};
    float tap_slop_at(float density) const { return tap_slop * ui::clamp_density(density); }
};

struct Press {
    Vec2 position{};
    std::uint64_t touch{};
};

struct Gestures {
    std::optional<Vec2> tap;
    std::optional<Press> press;
    bool dragging{};
    Vec2 drag{};
    float pinch{};
    std::optional<Vec2> at;
    bool touched{};
};

inline Gestures read_gestures(const Input &input, const GestureThresholds &thresholds = {}) {
    Gestures gestures;
    if (input.fingers.empty())
        return gestures;
    gestures.at = input.fingers.front().position;
    std::size_t down = 0;
    for (const Finger &finger : input.fingers) {
        down += finger.down ? 1 : 0;
        gestures.touched = gestures.touched || finger.started || finger.ended ||
                           finger.position.x != finger.previous.x || finger.position.y != finger.previous.y;
    }
    const auto under_older = [&input](const Finger &finger) {
        std::size_t holding = 0;
        for (const Finger &other : input.fingers)
            holding +=
                other.went_down < finger.went_down && (other.down || other.went_up > finger.went_up) ? 1 : 0;
        return holding >= finger.company;
    };
    const Finger *alone = nullptr;
    const float slop = thresholds.tap_slop_at(input.density);
    for (const Finger &finger : input.fingers) {
        const bool still = finger.farthest <= slop;
        if (finger.ended && still && under_older(finger))
            gestures.at = gestures.tap = finger.position;
        if (finger.down)
            alone = down == 1 ? &finger : nullptr;
    }
    if (alone && alone->farthest > slop) {
        gestures.dragging = true;
        gestures.drag = alone->position - alone->previous;
    } else if (alone && alone->company == 0) {
        gestures.press = Press{alone->position, alone->went_down};
    }
    if (down >= 2 && thresholds.pinch_step > 0) {
        const Finger *first = nullptr, *second = nullptr;
        for (const Finger &finger : input.fingers) {
            if (!finger.down)
                continue;
            if (!first)
                first = &finger;
            else if (!second)
                second = &finger;
        }
        const float now = length(first->position - second->position);
        const float before = length(first->previous - second->previous);
        gestures.pinch = (now - before) / thresholds.pinch_step;
    }
    return gestures;
}

}
