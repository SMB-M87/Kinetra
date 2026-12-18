#pragma once

#include <kinetra/runtime/ui/frame.h>

#include <cstdint>
#include <optional>
#include <string_view>

namespace kinetra::ui {

struct GripState {
    bool dragging{false};
    Vec2 grab{};
    Rect dragged{};
    std::optional<std::int64_t> finger;
};

struct GripArea {
    Rect area{};
    Rect bounds{};
    float margin{0};
    float snap{12};
};

struct GripDrag {
    Rect element{};
    Rect grip{};
    bool held{false};
    bool released{false};
};

Rect grip_rect(const Frame &frame, Rect element, Rect area);

GripDrag grip(Frame &frame, GripState &state, Rect element, const GripArea &area, std::string_view card);

Rect title_button_rect(const Frame &frame, Rect panel, int slot);

bool title_button(Frame &frame, Rect panel, int slot, std::string_view glyph, std::string_view card);

}
