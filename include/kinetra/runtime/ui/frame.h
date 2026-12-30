#pragma once

#include <kinetra/view/actions.h>
#include <kinetra/view/input.h>
#include <kinetra/view/motion.h>
#include <kinetra/view/ui/explain.h>
#include <kinetra/view/ui/layout.h>
#include <kinetra/view/ui/theme.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace kinetra {
class Runtime;
}

namespace kinetra::ui {

using WidgetId = std::uint64_t;

struct FollowedValue {
    WidgetId widget{};
    Follower follower{0};
    std::uint64_t frame{};
};

struct HeldFinger {
    WidgetId widget{};
    std::int64_t finger{};
};

struct FrameState {
    WidgetId active{};
    std::optional<HeldFinger> held{};
    std::optional<double> elapsed{};
    std::uint64_t frame{};
    std::vector<FollowedValue> followed{};

    void advance(double real_seconds) {
        elapsed = std::isfinite(real_seconds) && real_seconds > 0 ? real_seconds : 0;
        ++frame;
        std::erase_if(followed, [this](const FollowedValue &value) { return value.frame + 1 < frame; });
    }
};

class Frame {
  public:
    Frame(const Input &input, const Theme &theme, float scale, FrameState &state, Runtime *runtime = nullptr)
        : input_(input), theme_(theme), scale_(scale), state_(state), runtime_(runtime) {
        const PointState point = ui_actions(input).point;
        if (point.started || !point.held)
            state_.active = 0;
        if (held_finger())
            state_.active = state_.held->widget;
        else
            state_.held.reset();
    }
    Frame(const Input &, const Theme &&, float, FrameState &, Runtime * = nullptr) = delete;
    Frame(const Frame &) = delete;
    Frame &operator=(const Frame &) = delete;

    const Input &input() const { return input_; }
    const Theme &theme() const { return theme_; }
    float scale() const { return scale_; }
    Runtime *runtime() const { return runtime_; }

    WidgetId id(std::string_view label, std::string_view card) {
        std::uint64_t hash = 14695981039346656037ull;
        const auto mix = [&hash](std::string_view text) {
            for (const char c : text)
                hash = (hash ^ static_cast<unsigned char>(c)) * 1099511628211ull;
            hash = (hash ^ 0xffu) * 1099511628211ull;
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

    float follow(WidgetId widget, float target, double half_life) {
        if (!state_.elapsed || !std::isfinite(target))
            return target;
        auto &followed = state_.followed;
        const auto found =
            std::find_if(followed.begin(), followed.end(),
                         [widget](const FollowedValue &value) { return value.widget == widget; });
        if (found == followed.end()) {
            followed.push_back({widget, Follower(half_life, target), state_.frame});
            return target;
        }
        found->follower.follow(target);
        if (found->frame != state_.frame) {
            found->follower.advance(*state_.elapsed, theme_.motion);
            found->frame = state_.frame;
        }
        return found->follower.value();
    }
    WidgetId active() const { return state_.active; }
    void activate(WidgetId widget) { state_.active = widget; }
    void hold(WidgetId widget, const Finger &finger) {
        state_.held = HeldFinger{widget, finger.id};
        state_.active = widget;
    }
    const Finger *held_by(WidgetId widget) const {
        return state_.held && state_.held->widget == widget ? held_finger() : nullptr;
    }
    bool hovered(Rect rect, WidgetId widget) const {
        const Vec2 pointer = ui_actions(input_).point.position;
        return rect.contains(pointer) && !covered_.contains(pointer) &&
               (state_.active == 0 || state_.active == widget);
    }
    Rect cover(Rect rect) { return std::exchange(covered_, rect); }
    bool covered(Vec2 point) const { return covered_.contains(point); }

    void explain(Rect rect, std::string_view card) { explained_.add(rect, card); }
    void explain_world(std::span<const Vec2> core, float radius, std::string_view card) {
        explained_.add_world(core, radius, card);
    }
    void explain_world(std::span<const Vec2> core, float radius, SolidHeight rise, std::string_view card) {
        explained_.add_world(core, radius, card, rise);
    }
    const ExplainRegistry &explained() const { return explained_; }

  private:
    const Finger *held_finger() const {
        if (!state_.held)
            return nullptr;
        const auto found = std::ranges::find(input_.fingers, state_.held->finger, &Finger::id);
        return found != input_.fingers.end() ? &*found : nullptr;
    }

    const Input &input_;
    const Theme &theme_;
    float scale_;
    FrameState &state_;
    Runtime *runtime_;
    ExplainRegistry explained_;
    Rect covered_{};
    std::vector<std::pair<std::uint64_t, std::uint64_t>> seen_;
};

}
