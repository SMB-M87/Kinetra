#pragma once

#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/frame.h>
#include <kinetra/simulation/math.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/input.h>
#include <kinetra/view/ui/theme.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace kinetra::ui {

enum class TouchControlKind {
    stick,
    button,
};

enum class TouchCorner { bottom_left, bottom_right };

struct TouchStyle {
    float stick_radius{48};
    float button_radius{26};
    float margin{24};
    float gap{14};
    float reach{1.25f};
    float floating_reach{2.5f};
    float dead_zone{0.15f};
};

inline float touch_scale(Vec2 viewport) {
    return std::clamp(std::min(viewport.x, viewport.y) / 400.f, 0.6f, 1.5f);
}

struct TouchControlState {
    TouchControlKind kind{TouchControlKind::button};
    std::string label{};
    Vec2 center{};
    Vec2 origin{};
    float radius{};
    std::optional<std::int64_t> finger{};
    Vec2 knob{};
    Vec2 direction{};
    bool held{}, started{};
};

struct FreeSpan {
    float left{}, right{};

    float width() const { return std::max(0.f, right - left); }
};

void draw_touch_controls(Runtime &runtime, const Theme &theme, std::span<const TouchControlState> controls,
                         float scale);

template <typename A = NoAction>
    requires ActionEnum<A>
struct TouchControl {
    TouchControlKind kind{TouchControlKind::button};
    TouchCorner corner{TouchCorner::bottom_right};
    std::optional<A> action{};
    std::string label{};
    bool floats{};
};

template <typename A = NoAction>
    requires ActionEnum<A>
TouchControl<A> move_stick(TouchCorner corner = TouchCorner::bottom_left) {
    return {TouchControlKind::stick, corner, std::nullopt, {}, false};
}

template <typename A>
    requires ActionEnum<A>
TouchControl<A> action_stick(A action, TouchCorner corner = TouchCorner::bottom_right,
                             std::string label = {}) {
    return {TouchControlKind::stick, corner, action, std::move(label), false};
}

template <typename A>
    requires ActionEnum<A>
TouchControl<A> action_button(A action, std::string label, TouchCorner corner = TouchCorner::bottom_right) {
    return {TouchControlKind::button, corner, action, std::move(label), false};
}

template <typename A>
    requires ActionEnum<A>
TouchControl<A> floating(TouchControl<A> control) {
    control.floats = control.kind == TouchControlKind::stick;
    return control;
}

template <typename A = NoAction>
    requires ActionEnum<A>
class TouchControls {
  public:
    TouchControls() = default;
    explicit TouchControls(std::vector<TouchControl<A>> controls, TouchStyle style = {})
        : controls_(std::move(controls)), style_(style), states_(controls_.size()) {
        for (std::size_t i = 0; i < controls_.size(); ++i) {
            states_[i].kind = controls_[i].kind;
            states_[i].label = controls_[i].label;
        }
    }

    Actions<A> read(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,
                    Vec2 viewport) {
        Actions<A> actions = sense(input, bindings, previous, viewport);
        show(actions);
        return actions;
    }

    Actions<A> read(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,
                    Vec2 viewport, const Input &frame) {
        Actions<A> actions = sense(input, bindings, previous, viewport);
        if (typed(frame) && !touched_)
            actions.device = Device::keyboard;
        show(actions);
        return actions;
    }

    bool shown() const { return shown_; }
    std::span<const TouchControlState> states() const { return states_; }
    std::vector<Rect> areas(const Theme &theme) const {
        std::vector<Rect> areas;
        if (!shown_)
            return areas;
        for (const TouchControlState &state : states_) {
            const bool stick = state.kind == TouchControlKind::stick;
            const Vec2 at = stick ? state.origin : state.center;
            Vec2 low = at - Vec2{state.radius, state.radius}, high = at + Vec2{state.radius, state.radius};
            if (stick && !state.label.empty()) {
                const float width = text_width(theme, TextRole::small, state.label) * scale_;
                const float height = text_height(theme, TextRole::small) * scale_;
                low = {std::min(low.x, at.x - width / 2), low.y - theme.metrics.gap * scale_ - height};
                high.x = std::max(high.x, at.x + width / 2);
            }
            areas.push_back({low, high - low});
        }
        return areas;
    }
    void explain(Frame &frame, std::span<const std::string_view> cards) const {
        if (!shown_)
            return;
        for (std::size_t i = 0; i < states_.size() && i < cards.size(); ++i) {
            const Vec2 reach{states_[i].radius, states_[i].radius};
            frame.explain({states_[i].center - reach, reach * 2}, cards[i]);
        }
    }
    FreeSpan free_span(Vec2 viewport) const {
        FreeSpan span{0, viewport.x};
        if (!shown_)
            return span;
        for (const TouchControlState &state : states_)
            if (state.center.x < viewport.x / 2)
                span.left = std::max(span.left, state.center.x + state.radius);
            else
                span.right = std::min(span.right, state.center.x - state.radius);
        return span;
    }
    bool holds(std::int64_t id) const {
        return std::any_of(states_.begin(), states_.end(),
                           [id](const TouchControlState &state) { return state.finger == id; });
    }

    void draw(Runtime &runtime, const Theme &theme) const {
        if (shown_)
            draw_touch_controls(runtime, theme, states_, scale_);
    }

  private:
    Actions<A> sense(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,
                     Vec2 viewport) {
        layout(viewport);
        const bool shown_before = previous.device == Device::touch;
        for (TouchControlState &state : states_)
            if (state.finger && !find(input, *state.finger))
                release(state);
        if (shown_before)
            for (const Finger &finger : input.fingers)
                if (finger.started && !holds(finger.id))
                    claim(finger);
        Input free = input;
        std::erase_if(free.fingers, [this](const Finger &finger) { return holds(finger.id); });
        alone_among_free(free);
        Actions<A> actions = read_actions(free, bindings, previous);
        bool touched = false;
        for (std::size_t i = 0; i < states_.size(); ++i) {
            TouchControlState &state = states_[i];
            const bool was_held = state.held;
            clear(state);
            const Finger *finger = state.finger ? find(input, *state.finger) : nullptr;
            if (finger) {
                touched = touched || finger->started || finger->ended ||
                          finger->position.x != finger->previous.x ||
                          finger->position.y != finger->previous.y;
                if (!finger->ended)
                    follow(state, *finger, was_held);
                else if (finger->started && state.kind == TouchControlKind::button)
                    state.started = true;
            }
            if (finger && finger->ended)
                release(state);
        }
        touched_ = touched;
        if (touched)
            actions.device = Device::touch;
        return actions;
    }

    void show(Actions<A> &actions) {
        shown_ = actions.device == Device::touch;
        for (std::size_t i = 0; i < states_.size(); ++i)
            if (shown_)
                apply(controls_[i], states_[i], actions);
            else
                clear(states_[i]);
    }

    static const Finger *find(const Input &input, std::int64_t id) {
        for (const Finger &finger : input.fingers)
            if (finger.id == id)
                return &finger;
        return nullptr;
    }

    void alone_among_free(Input &free) {
        const auto gone = [&free](std::uint64_t went_down) {
            return std::none_of(free.fingers.begin(), free.fingers.end(),
                                [went_down](const Finger &finger) { return finger.went_down == went_down; });
        };
        std::erase_if(shared_, gone);
        std::erase_if(seen_, gone);
        const auto in = [](const std::vector<std::uint64_t> &list, const Finger &finger) {
            return std::find(list.begin(), list.end(), finger.went_down) != list.end();
        };
        auto mark = [this, &in](const Finger &finger) {
            if (!in(shared_, finger))
                shared_.push_back(finger.went_down);
        };
        for (const Finger &finger : free.fingers)
            if (!in(seen_, finger)) {
                seen_.push_back(finger.went_down);
                if (!finger.started && finger.company > 0)
                    mark(finger);
            }
        for (std::size_t i = 0; i < free.fingers.size(); ++i)
            for (std::size_t j = i + 1; j < free.fingers.size(); ++j)
                if (overlapped(free.fingers[i], free.fingers[j])) {
                    mark(free.fingers[i]);
                    mark(free.fingers[j]);
                }
        for (Finger &finger : free.fingers)
            if (!in(shared_, finger))
                finger.company = 0;
    }

    void layout(Vec2 viewport) {
        viewport_ = viewport;
        scale_ = touch_scale(viewport);
        const float margin = style_.margin * scale_, gap = style_.gap * scale_;
        for (TouchCorner corner : {TouchCorner::bottom_left, TouchCorner::bottom_right}) {
            float bottom = viewport.y - margin;
            for (std::size_t i = 0; i < controls_.size(); ++i) {
                if (controls_[i].corner != corner)
                    continue;
                const float radius =
                    scale_ * (controls_[i].kind == TouchControlKind::stick ? style_.stick_radius
                                                                           : style_.button_radius);
                const float x =
                    corner == TouchCorner::bottom_left ? margin + radius : viewport.x - margin - radius;
                states_[i].radius = radius;
                states_[i].center = {x, bottom - radius};
                if (!states_[i].finger || !controls_[i].floats)
                    states_[i].origin = states_[i].center;
                bottom -= 2 * radius + gap;
            }
        }
    }

    void claim(const Finger &finger) {
        std::optional<std::size_t> best;
        float nearest = 0;
        for (std::size_t i = 0; i < states_.size(); ++i) {
            const TouchControlState &state = states_[i];
            const float distance = length(finger.start - state.center);
            if (state.finger || distance > state.radius * reach(controls_[i]) ||
                !beside(controls_[i], finger))
                continue;
            if (!best || distance < nearest) {
                best = i;
                nearest = distance;
            }
        }
        if (!best)
            return;
        TouchControlState &state = states_[*best];
        state.finger = finger.id;
        if (controls_[*best].floats)
            state.origin = finger.start;
    }

    float reach(const TouchControl<A> &control) const {
        return control.floats ? std::max(style_.reach, style_.floating_reach) : style_.reach;
    }

    bool beside(const TouchControl<A> &control, const Finger &finger) const {
        if (!control.floats)
            return true;
        return control.corner == TouchCorner::bottom_left ? finger.start.x < viewport_.x / 2
                                                          : finger.start.x >= viewport_.x / 2;
    }

    static void clear(TouchControlState &state) {
        state.knob = state.direction = {};
        state.held = state.started = false;
    }

    static void release(TouchControlState &state) {
        state.finger.reset();
        state.origin = state.center;
    }

    void follow(TouchControlState &state, const Finger &finger, bool was_held) const {
        if (state.kind == TouchControlKind::button) {
            state.held = true;
            state.started = finger.started || !was_held;
            return;
        }
        const Vec2 offset = finger.position - state.origin;
        const float distance = length(offset);
        if (distance <= 0 || state.radius <= 0)
            return;
        const float reach = std::min(distance, state.radius);
        state.knob = offset * (reach / distance);
        const float deflection = reach / state.radius;
        if (deflection <= style_.dead_zone)
            return;
        const float strength = (deflection - style_.dead_zone) / (1 - style_.dead_zone);
        state.direction = Vec2{offset.x, -offset.y} * (strength / distance);
        state.held = true;
        state.started = !was_held;
    }

    static void apply(const TouchControl<A> &control, const TouchControlState &state, Actions<A> &actions) {
        if (control.kind == TouchControlKind::stick && !control.action) {
            actions.move.x = std::clamp(actions.move.x + state.direction.x, -1.f, 1.f);
            actions.move.y = std::clamp(actions.move.y + state.direction.y, -1.f, 1.f);
            return;
        }
        if (!control.action)
            return;
        const auto index = static_cast<std::size_t>(*control.action);
        ButtonState &button = actions.app.at(index);
        button.held = button.held || state.held;
        button.started = button.started || state.started;
        if (control.kind == TouchControlKind::stick)
            actions.stick.at(index) = state.direction;
    }

    std::vector<TouchControl<A>> controls_;
    TouchStyle style_{};
    std::vector<TouchControlState> states_;
    std::vector<std::uint64_t> shared_;
    std::vector<std::uint64_t> seen_;
    Vec2 viewport_{};
    float scale_{1};
    bool shown_{};
    bool touched_{};
};

}
