#pragma once

#include <kinetra/view/motion.h>
#include <kinetra/view/scene_camera.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <optional>
#include <stdexcept>
#include <string_view>

namespace kinetra {

struct ViewSettings {
    ViewMode mode{ViewMode::flat};
};

inline constexpr std::array view_modes{ViewMode::flat, ViewMode::angled, ViewMode::perspective};

constexpr std::string_view view_name(ViewMode mode) {
    switch (mode) {
    case ViewMode::flat:
        return "2D";
    case ViewMode::angled:
        return "2.5D";
    case ViewMode::perspective:
        return "3D";
    }
    throw std::invalid_argument("Unknown ViewMode value");
}

constexpr std::optional<ViewMode> view_named(std::string_view name) {
    for (const ViewMode mode : view_modes)
        if (view_name(mode) == name)
            return mode;
    return std::nullopt;
}

struct SceneViews {
    SceneView angled{angled_view};
    SceneView perspective{perspective_view};
};

class ViewSwitch {
  public:
    static constexpr double seconds = 0.4;

    explicit ViewSwitch(ViewMode mode = ViewMode::flat, const SceneViews &views = {})
        : views_{limited(views.angled), limited(views.perspective)} {
        if (views_.angled.mode != ViewMode::angled || views_.perspective.mode != ViewMode::perspective)
            throw std::invalid_argument("A view switch needs an angled and a perspective view");
        from_ = to_ = view_ = view_of(mode);
    }

    ViewMode mode() const { return to_.mode; }
    const SceneView &view() const { return view_; }
    bool settled() const { return view_ == to_; }

    void follow(ViewMode mode) {
        const SceneView next = view_of(mode);
        if (next == to_)
            return;
        from_ = view_;
        to_ = next;
        progress_ = 0;
    }

    void advance(double real_seconds, const ui::Motion &motion) {
        if (settled())
            return;
        const double duration = transition_seconds(seconds, motion);
        progress_ = duration > 0 ? progress_ + detail::motion_step(real_seconds) / duration : 1;
        view_ = progress_ < 1 ? between(smoothstep(static_cast<float>(progress_))) : to_;
    }

  private:
    SceneView view_of(ViewMode mode) const {
        switch (mode) {
        case ViewMode::flat:
            return {};
        case ViewMode::angled:
            return views_.angled;
        case ViewMode::perspective:
            return views_.perspective;
        }
        throw std::invalid_argument("Unknown ViewMode value");
    }
    SceneView between(float share) const {
        const bool wide = from_.mode == ViewMode::perspective || to_.mode == ViewMode::perspective;
        const auto field = [](const SceneView &view) {
            return std::max(view.field_of_view, minimum_field_of_view);
        };
        return limited({wide ? ViewMode::perspective : ViewMode::angled,
                        std::lerp(from_.tilt, to_.tilt, share),
                        from_.turn + wrapped_angle(to_.turn - from_.turn) * share,
                        wide ? std::lerp(field(from_), field(to_), share) : 0});
    }

    SceneViews views_;
    SceneView from_, to_, view_;
    double progress_{};
};

}
