#pragma once
// On-screen controls for touch: a virtual stick for a direction and a round button for an
// action, drawn by Kinetra in the theme's style, the same in every application. An
// application only says which of its actions it shows and in which bottom corner
// (TouchControl); TouchControls reads them with the rest of its actions and draws them while
// touch is the last device used (Actions::device), so keyboard and mouse players never see
// them.
//
// A finger that goes down on a shown control belongs to it until it lifts: the controls take
// it out of the Input that read_actions() sees, so a stick never pans the view, never taps and
// never pinches. Two sticks held by two fingers at once (move and aim) each read their own
// finger. Kinetra's own overlays read the window's Input and see every finger; the controls
// sit in the bottom corners, clear of the toolbar.
//
// Headless: TouchControls::read() is a function of the frame's Input, the frame before's
// Actions and the fingers each control holds, so a SyntheticInput drives every test without
// a window. Only draw() needs a Runtime.

#include <kinetra/runtime/ui/draw.h>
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
#include <utility>
#include <vector>

namespace kinetra::ui {

/// The two kinds of on-screen control.
enum class TouchControlKind {
    /// A virtual stick: its direction is where the finger is from the stick's middle.
    stick,
    /// A button: held while its finger is down.
    button,
};

/// The bottom corner a control sits in. The first control of a corner sits in the corner; each
/// further one sits above the one before.
enum class TouchCorner { bottom_left, bottom_right };

/// Sizes and feel of the controls, in panel pixels (times touch_scale()).
struct TouchStyle {
    /// Radius of a stick's ring; draw_touch_controls() draws its knob 0.45 of it.
    float stick_radius{48};
    /// Radius of a button.
    float button_radius{26};
    /// Space from the window's edges, and between two controls of one corner.
    float margin{24};
    float gap{14};
    /// A finger that goes down within this many radii of a control's middle takes it: a little
    /// more than the drawn control, as fingers are wide.
    float reach{1.25f};
    /// Part of a stick's radius around its middle that reads as no direction.
    float dead_zone{0.15f};
};

/// Screen pixels per panel pixel of the controls in a window of `viewport` logical pixels: 1
/// for a window 400 pixels on its short side, between 0.6 and 1.5.
inline float touch_scale(Vec2 viewport) {
    return std::clamp(std::min(viewport.x, viewport.y) / 400.f, 0.6f, 1.5f);
}

/// One control as it is this frame: where it is, what its finger does, and what draw() needs.
struct TouchControlState {
    TouchControlKind kind{TouchControlKind::button};
    std::string label{};
    /// Its middle and radius in logical window pixels (Y down).
    Vec2 center{};
    float radius{};
    /// The finger that holds it; none while no finger does.
    std::optional<std::int64_t> finger{};
    /// A stick's knob: its offset from the middle in logical window pixels (Y down), at most
    /// the radius; zero for a button and for a stick without a finger.
    Vec2 knob{};
    /// A stick's direction, each axis in [-1, 1] and its length at most 1, Y up: zero within
    /// the dead zone and without a finger, then growing from zero at the dead zone's edge to
    /// one at the ring.
    Vec2 direction{};
    /// A button: held while its finger is down. A stick: held while it points (direction not
    /// zero). Started in the frame it becomes held.
    bool held{}, started{};
};

/// Draws `controls` in `theme`'s control style, `scale` screen pixels per panel pixel: a stick
/// as a ring with its knob, a button with its label. Round in a theme with rounded corners,
/// square in one without (a pixel theme). A held control is lit.
void draw_touch_controls(Runtime &runtime, const Theme &theme, std::span<const TouchControlState> controls,
                         float scale);

/// One on-screen control an application shows, for its actions `A`.
template <typename A = NoAction>
    requires ActionEnum<A>
struct TouchControl {
    TouchControlKind kind{TouchControlKind::button};
    TouchCorner corner{TouchCorner::bottom_right};
    /// A stick without an action is movement: it adds to Actions::move. A stick with an action
    /// holds that action while it points and sets the action's Actions::stick (an aim stick
    /// that fires while held). A button holds its action while its finger is down; a button
    /// without an action does nothing.
    std::optional<A> action{};
    /// Drawn on a button, and over a stick.
    std::string label{};
};

/// A stick for movement (Actions::move) in `corner`.
template <typename A = NoAction>
    requires ActionEnum<A>
TouchControl<A> move_stick(TouchCorner corner = TouchCorner::bottom_left) {
    return {TouchControlKind::stick, corner, std::nullopt, {}};
}

/// A stick that holds `action` while it points and sets its Actions::stick.
template <typename A>
    requires ActionEnum<A>
TouchControl<A> action_stick(A action, TouchCorner corner = TouchCorner::bottom_right,
                             std::string label = {}) {
    return {TouchControlKind::stick, corner, action, std::move(label)};
}

/// A button that holds `action` while its finger is down.
template <typename A>
    requires ActionEnum<A>
TouchControl<A> action_button(A action, std::string label, TouchCorner corner = TouchCorner::bottom_right) {
    return {TouchControlKind::button, corner, action, std::move(label)};
}

/// The on-screen controls of one application: read them each frame in place of read_actions(),
/// draw them after the scene. Keeps which finger holds which control from frame to frame.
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

    /// The actions of the frame `input` in a window of `viewport` logical pixels, as
    /// read_actions(input, bindings, previous) reads them, with the controls added. While the
    /// controls are shown (the frame before's device was touch), a finger that goes down on one
    /// takes it until it lifts or the window loses focus; read_actions() never sees that finger,
    /// and the other fingers read as if it were not there: a tap beside a held stick is a tap.
    /// A movement stick adds to Actions::move (each axis then clamped to [-1, 1]); an action's
    /// stick or button holds and starts the action, as its keys do. A held control's finger
    /// that goes down, moves or lifts makes the device touch. A control keeps its finger while
    /// a key or the mouse hides the controls: a stick held still goes on moving or firing
    /// until its finger lifts.
    Actions<A> read(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous,
                    Vec2 viewport) {
        layout(viewport);
        const bool shown_before = previous.device == Device::touch;
        // A finger gone without lifting (focus lost) frees its control.
        for (TouchControlState &state : states_)
            if (state.finger && !find(input, *state.finger))
                state.finger.reset();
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
            state.knob = state.direction = {};
            state.held = state.started = false;
            const Finger *finger = state.finger ? find(input, *state.finger) : nullptr;
            if (finger) {
                touched = touched || finger->started || finger->ended ||
                          finger->position.x != finger->previous.x ||
                          finger->position.y != finger->previous.y;
                if (!finger->ended)
                    follow(state, *finger, was_held);
                else if (finger->started && state.kind == TouchControlKind::button)
                    state.started = true; // a tap within one frame presses it once
            }
            apply(controls_[i], state, actions);
            if (finger && finger->ended)
                state.finger.reset();
        }
        if (touched)
            actions.device = Device::touch;
        shown_ = actions.device == Device::touch;
        return actions;
    }

    /// Whether the controls are shown this frame: touch is the device of the last read().
    bool shown() const { return shown_; }
    /// Each control as the last read() left it, in the order of the constructor.
    std::span<const TouchControlState> states() const { return states_; }
    /// Whether the finger `id` holds a control.
    bool holds(std::int64_t id) const {
        return std::any_of(states_.begin(), states_.end(),
                           [id](const TouchControlState &state) { return state.finger == id; });
    }

    /// Draws the controls in `theme` while they are shown (shown()); nothing otherwise.
    void draw(Runtime &runtime, const Theme &theme) const {
        if (shown_)
            draw_touch_controls(runtime, theme, states_, scale_);
    }

  private:
    static const Finger *find(const Input &input, std::int64_t id) {
        for (const Finger &finger : input.fingers)
            if (finger.id == id)
                return &finger;
        return nullptr;
    }

    /// Counts the company of `free`'s fingers among themselves: a finger on a control is no
    /// one's company, so a tap beside a held control is a tap. A free finger that shared the
    /// screen with another free finger is remembered as shared until it leaves; one that never
    /// did gets no company. A finger first seen after the frame it went down keeps its own. Two fingers that
    /// were down together are both in some frame, where their event numbers (Finger::went_down, went_up) show
    /// it.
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
        // A finger first seen after the frame it went down (read() skipped frames) may have met
        // free fingers these controls never saw: it keeps the company it has.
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

    /// Places every control for a window of `viewport` logical pixels.
    void layout(Vec2 viewport) {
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
                bottom -= 2 * radius + gap;
            }
        }
    }

    /// Gives `finger` the nearest free control within its reach, if any.
    void claim(const Finger &finger) {
        TouchControlState *best = nullptr;
        float nearest = 0;
        for (TouchControlState &state : states_) {
            const float distance = length(finger.start - state.center);
            if (state.finger || distance > state.radius * style_.reach)
                continue;
            if (!best || distance < nearest) {
                best = &state;
                nearest = distance;
            }
        }
        if (best)
            best->finger = finger.id;
    }

    /// What `finger`, down, does to its control this frame.
    void follow(TouchControlState &state, const Finger &finger, bool was_held) const {
        if (state.kind == TouchControlKind::button) {
            state.held = true;
            state.started = finger.started;
            return;
        }
        const Vec2 offset = finger.position - state.center;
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

    /// Adds what `state` reads to `actions`, as `control` says.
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
    /// The free fingers that shared the screen with another free finger, by Finger::went_down.
    std::vector<std::uint64_t> shared_;
    /// The free fingers of the last read(), by Finger::went_down.
    std::vector<std::uint64_t> seen_;
    float scale_{1};
    bool shown_{};
};

} // namespace kinetra::ui
