#pragma once
// One frame of the UI kit (SMB-M87/Kinetra-Lab#701), the immediate mode it works in: each
// frame the application makes a Frame from that frame's input and calls the widgets
// (runtime/ui/widgets.h) in drawing order, `if (ui::button(frame, rect, "RUN", "demo.run"))`.
// A widget draws itself, answers its input and registers its card in the same call, so it is
// picked exactly where it is drawn. Widgets keep no state of their own: what lasts from frame
// to frame is the caller's, in FrameState and in small values such as a list's ListState.
//
// A Frame without a Runtime draws nothing and still answers input and registers cards, so
// tests drive widgets with a SyntheticInput and no window.

#include <kinetra/view/actions.h>
#include <kinetra/view/input.h>
#include <kinetra/view/ui/explain.h>
#include <kinetra/view/ui/layout.h>
#include <kinetra/view/ui/theme.h>

#include <cstdint>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace kinetra {
class Runtime;
}

namespace kinetra::ui {

/// Names one widget across frames. Frame::id() makes one from what the caller passes the
/// widget; zero names none.
using WidgetId = std::uint64_t;

/// What lasts from one frame to the next: the widget the left button went down on, which
/// keeps the pointer while the button is held (a slider being dragged). Keep one per screen
/// of widgets and pass it to every Frame. Starts with no widget.
struct FrameState {
    WidgetId active{};
};

/// One frame's input, look and scale, and what its widgets registered. Make one per frame,
/// call the widgets, then read explained(). Holds references to its arguments: they must
/// outlive it.
class Frame {
  public:
    /// `scale` is screen pixels per panel pixel, which every theme metric and text size is
    /// multiplied by; rectangles passed to widgets are logical screen pixels already. Without
    /// `runtime`, widgets draw nothing. A left button that is up, or that went down since the
    /// previous frame, releases the active widget: a new press always starts a new hold, also
    /// when the release of the previous one fell in the same poll.
    Frame(const Input &input, const Theme &theme, float scale, FrameState &state, Runtime *runtime = nullptr)
        : input_(input), theme_(theme), scale_(scale), state_(state), runtime_(runtime) {
        const PointState point = ui_actions(input).point;
        if (point.started || !point.held)
            state_.active = 0;
    }
    Frame(const Frame &) = delete;
    Frame &operator=(const Frame &) = delete;

    const Input &input() const { return input_; }
    const Theme &theme() const { return theme_; }
    float scale() const { return scale_; }
    /// Where widgets draw; null when they draw nothing.
    Runtime *runtime() const { return runtime_; }

    /// The id of a widget shown with `label` and `card`. Widgets that share both get ids by
    /// the order of their calls this frame, so each keeps its own id while that order stays.
    WidgetId id(std::string_view label, std::string_view card) {
        std::uint64_t hash = 14695981039346656037ull; // FNV-1a
        const auto mix = [&hash](std::string_view text) {
            for (const char c : text)
                hash = (hash ^ static_cast<unsigned char>(c)) * 1099511628211ull;
            hash = (hash ^ 0xffu) * 1099511628211ull; // Ends the field: ("a", "b") is not ("ab", "").
        };
        mix(label);
        mix(card);
        std::uint64_t occurrence = 0;
        for (auto &[seen, count] : seen_)
            if (seen == hash) {
                occurrence = ++count;
                break;
            }
        if (occurrence == 0)
            seen_.emplace_back(hash, 0);
        const WidgetId result = hash ^ (occurrence * 0x9e3779b97f4a7c15ull);
        return result == 0 ? 1 : result;
    }

    /// The widget holding the pointer, zero for none.
    WidgetId active() const { return state_.active; }
    /// Gives the pointer to `widget` until the left button goes up.
    void activate(WidgetId widget) { state_.active = widget; }
    /// Whether the pointer lies in `rect`, outside the covered rectangle, and no other widget
    /// holds it: the look under the pointer, and where a press acts.
    bool hovered(Rect rect, WidgetId widget) const {
        const Vec2 pointer = ui_actions(input_).point.position;
        return rect.contains(pointer) && !covered_.contains(pointer) &&
               (state_.active == 0 || state_.active == widget);
    }
    /// Keeps the widgets called after this from taking the pointer inside `rect`, until the next
    /// cover(); an empty `rect` covers nothing. For an overlay drawn late in the frame over the
    /// widgets, such as the cards' panel (runtime/ui/cards.h): cover its place of last frame
    /// first thing, and the overlay uncovers it before its own controls.
    void cover(Rect rect) { covered_ = rect; }
    /// Whether `point` lies in the covered rectangle: for a widget that picks by a finger's
    /// position rather than the pointer, as hovered() does for the pointer.
    bool covered(Vec2 point) const { return covered_.contains(point); }

    /// Records that `rect` shows what `card` explains; every widget calls this.
    void explain(Rect rect, std::string_view card) { explained_.add(rect, card); }
    /// Records a world object for `card`; see ExplainRegistry::add_world(). Applications call
    /// ui::explain() of runtime/ui/explain_mode.h, which takes the object's shape.
    void explain_world(std::span<const Vec2> core, float radius, std::string_view card) {
        explained_.add_world(core, radius, card);
    }
    /// What this frame's widgets registered, in drawing order.
    const ExplainRegistry &explained() const { return explained_; }

  private:
    const Input &input_;
    const Theme &theme_;
    float scale_;
    FrameState &state_;
    Runtime *runtime_;
    ExplainRegistry explained_;
    Rect covered_{};
    /// Hashes of (label, card) used this frame, with how often each came again.
    std::vector<std::pair<std::uint64_t, std::uint64_t>> seen_;
};

} // namespace kinetra::ui
