#include <kinetra/runtime/ui/grip.h>

#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/ui/placement.h>

#include <cmath>
#include <cstdint>
#include <optional>

namespace kinetra::ui {
namespace {
/// The grip's sign: two columns of three dots, in the bitmap font's 5 × 7 layout.
constexpr IconBitmap grip_sign{0b00000, 0b01010, 0b00000, 0b01010, 0b00000, 0b01010, 0b00000};

/// The side of a grip and of a title-row button in screen pixels: the theme's row height.
float square(const Frame &frame) {
    return frame.theme().metrics.row_height * frame.scale();
}

/// `rect` dragged by the pointer at `pointer`, grabbed at `grab`, snapped and kept inside.
Rect dragged_to(const Frame &frame, Rect rect, Vec2 pointer, Vec2 grab, const GripArea &area) {
    const float scale = frame.scale();
    const Rect moved{pointer - grab, rect.size};
    return kept_inside(snapped_drop(moved, area.area, area.margin * scale, area.snap * scale), area.bounds);
}

void draw_grip(Frame &frame, Rect rect, bool lit) {
    Runtime *runtime = frame.runtime();
    if (!runtime)
        return;
    const Theme &theme = frame.theme();
    const float scale = frame.scale();
    draw_frame(*runtime, rect, control_frame(theme, lit), scale);
    draw_glyph(*runtime, grip_sign,
               {std::round(rect.left() + (rect.size.x - 5 * scale) / 2),
                std::round(rect.top() + (rect.size.y - 7 * scale) / 2)},
               scale, lit ? theme.colors.bright : theme.colors.text);
}
} // namespace

Rect grip_rect(const Frame &frame, Rect element, Rect area) {
    const float side = square(frame);
    const float left = element.left() - side >= area.left() ? element.left() - side : element.left();
    return {{left, element.top()}, {side, side}};
}

GripDrag grip(Frame &frame, GripState &state, Rect element, const GripArea &area, std::string_view card) {
    const WidgetId id = frame.id("grip", card);
    const Input &input = frame.input();
    const PointState point = ui_actions(input).point;
    const auto finger_named = [&input](std::int64_t name) -> const Finger * {
        for (const Finger &finger : input.fingers)
            if (finger.id == name)
                return &finger;
        return nullptr;
    };
    GripDrag result{element, {}, false, false};

    if (state.dragging) {
        // A finger's drag lasts while that finger is down; the mouse's while the Frame keeps the
        // grip active, which it lets go when the button goes up or a new press begins.
        const Finger *finger = state.finger ? finger_named(*state.finger) : nullptr;
        const bool held = state.finger ? finger && finger->down : frame.active() == id;
        // The release frame still moves the element to where the finger or the mouse went up,
        // unless a new press began there, which says nothing of where this drag ended.
        if (state.finger ? finger != nullptr : held || !point.started)
            state.dragged = dragged_to(frame, state.dragged, finger ? finger->position : point.position,
                                       state.grab, area);
        if (held) {
            frame.activate(id);
        } else {
            state.dragging = false;
            state.finger.reset();
            result.released = true;
        }
        result.element = state.dragged;
        result.held = held;
    }
    if (!state.dragging && !result.released) {
        const Rect handle = grip_rect(frame, result.element, area.area);
        const auto start = [&](Vec2 at, std::optional<std::int64_t> finger) {
            frame.activate(id);
            state.dragging = true;
            state.finger = finger;
            state.grab = at - result.element.corner;
            state.dragged = result.element;
            result.held = true;
        };
        if (input.fingers.empty()) {
            if (point.started && frame.hovered(handle, id))
                start(point.position, std::nullopt);
        } else if (frame.active() == 0 || frame.active() == id) {
            for (const Finger &finger : input.fingers)
                if (finger.started && handle.contains(finger.start) && !frame.covered(finger.start)) {
                    start(finger.start, finger.id);
                    // A tap within one frame is taken, and moves nothing.
                    state.dragging = finger.down;
                    if (!finger.down)
                        state.finger.reset();
                    break;
                }
        }
    }
    result.grip = grip_rect(frame, result.element, area.area);
    frame.explain(result.grip, card);
    draw_grip(frame, result.grip, result.held || frame.hovered(result.grip, id));
    return result;
}

Rect title_button_rect(const Frame &frame, Rect panel, int slot) {
    const float side = square(frame);
    return {{panel.right() - static_cast<float>(slot + 1) * side, panel.top()}, {side, side}};
}

bool title_button(Frame &frame, Rect panel, int slot, std::string_view glyph, std::string_view card) {
    return button(frame, title_button_rect(frame, panel, slot), glyph, card);
}

} // namespace kinetra::ui
