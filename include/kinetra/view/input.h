#pragma once

#include <kinetra/simulation/math.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace kinetra {

enum class Key {
    w,
    a,
    s,
    d,
    q,
    e,
    up,
    down,
    left,
    right,
    space,
    r,
    g,
    tab,
    f,
    p,
    t,
    c,
    escape,
    h,
    enter,
    m,
    shift,
    v,
    backquote,
    one,
    two,
    three,
    four,
    five,
    six,
    control,
    backspace,
    pad_a,
    pad_b,
    pad_up,
    pad_down,
    pad_left,
    pad_right,
    b,
    u,
    f9,
    z,
    y,
    del,
    count
};
enum class MouseButton { left, right };

struct Finger {
    std::int64_t id{};
    Vec2 position{}, start{}, previous{};
    float farthest{};
    std::size_t company{};
    bool down{}, started{}, ended{};
    std::uint64_t went_down{}, went_up{};
};

inline bool overlapped(const Finger &a, const Finger &b) {
    return (b.went_up == 0 || a.went_down < b.went_up) && (a.went_up == 0 || b.went_down < a.went_up);
}

enum class FileOutcome { chosen, cancelled, failed };

struct FileAnswer {
    FileOutcome outcome{FileOutcome::cancelled};
    std::string path{};
    std::string reason{};
};

struct Input {
    std::array<bool, static_cast<std::size_t>(Key::count)> held{}, pressed{};
    Vec2 mouse{};
    bool clicked{}, mouse_down{};
    bool right_clicked{}, right_mouse_down{};
    float wheel{};
    std::string text;
    std::vector<std::string> dropped{};
    std::optional<FileAnswer> file{};
    bool focus_lost{};
    bool other_pressed{};
    std::vector<Finger> fingers{};
    std::uint64_t touch_events{};
    float density{1};
    bool down(Key key) const { return held.at(static_cast<std::size_t>(key)); }
    bool hit(Key key) const { return pressed.at(static_cast<std::size_t>(key)); }
};
inline Finger *finger_down(Input &input, std::int64_t id) {
    for (Finger &finger : input.fingers)
        if (finger.down && finger.id == id)
            return &finger;
    return nullptr;
}

inline bool touch_down(Input &input, std::int64_t id, Vec2 position) {
    if (finger_down(input, id))
        return false;
    input.fingers.push_back(
        {id, position, position, position, 0, 0, true, true, false, ++input.touch_events, 0});
    std::size_t down = 0;
    for (const Finger &finger : input.fingers)
        down += finger.down ? 1 : 0;
    for (Finger &finger : input.fingers)
        if (finger.down)
            finger.company = std::max(finger.company, down - 1);
    return true;
}
inline bool touch_move(Input &input, std::int64_t id, Vec2 position) {
    Finger *finger = finger_down(input, id);
    if (!finger)
        return false;
    finger->position = position;
    finger->farthest = std::max(finger->farthest, length(position - finger->start));
    return true;
}
inline bool touch_up(Input &input, std::int64_t id, Vec2 position) {
    if (!touch_move(input, id, position))
        return false;
    Finger *finger = finger_down(input, id);
    finger->down = false;
    finger->ended = true;
    finger->went_up = ++input.touch_events;
    return true;
}
inline void next_touch_frame(Input &input) {
    std::erase_if(input.fingers, [](const Finger &finger) { return !finger.down; });
    for (Finger &finger : input.fingers) {
        finger.started = false;
        finger.previous = finger.position;
    }
}

inline Input without_keys(Input input) {
    input.held.fill(false);
    input.pressed.fill(false);
    input.other_pressed = false;
    input.text.clear();
    return input;
}

inline Input without_keys(Input input, std::span<const Key> keys) {
    for (Key key : keys)
        input.held.at(static_cast<std::size_t>(key)) = input.pressed.at(static_cast<std::size_t>(key)) =
            false;
    return input;
}

struct Color {
    float r{}, g{}, b{}, a{1};
};

}
